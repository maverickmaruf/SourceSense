"""SourceSense – WebSocket live feed router."""
import asyncio
import json
import logging
from typing import Optional

from fastapi import APIRouter, WebSocket, WebSocketDisconnect, Depends
from sqlalchemy.ext.asyncio import AsyncSession
from sqlalchemy import asc, desc, select

from app.database import AsyncSessionLocal
from app.models.reading import Reading
from app.services.reading_serialize import reading_to_dict

logger = logging.getLogger(__name__)
router = APIRouter(tags=["websocket"])

# Connection manager
class ConnectionManager:
    def __init__(self):
        self._connections: dict[int, list[WebSocket]] = {}

    async def connect(self, ws: WebSocket, node_id: int):
        await ws.accept()
        self._connections.setdefault(node_id, []).append(ws)
        logger.info("WS connected: node %d (total: %d)", node_id, len(self._connections[node_id]))

    def disconnect(self, ws: WebSocket, node_id: int):
        conns = self._connections.get(node_id, [])
        if ws in conns:
            conns.remove(ws)

    async def broadcast(self, node_id: int, data: dict):
        conns = self._connections.get(node_id, [])
        dead = []
        for ws in conns:
            try:
                await ws.send_json(data)
            except Exception:
                dead.append(ws)
        for ws in dead:
            conns.remove(ws)

    async def broadcast_all(self, data: dict):
        for node_id in list(self._connections.keys()):
            await self.broadcast(node_id, data)


manager = ConnectionManager()


POLL_SECONDS = 2
MAX_PER_POLL = 50


@router.websocket("/ws/live/{node_id}")
async def ws_live_feed(ws: WebSocket, node_id: int):
    """
    Live packet stream for one node.

    On connect it sends the newest stored reading, then every reading that
    arrives after it, one message per packet, in arrival order (by id). Nothing
    is skipped when several packets land between two polls, and a late packet
    with an older timestamp (for example a backlog the device flushes after a
    Wi-Fi drop) is still delivered. Each message carries every stored field.
    """
    await manager.connect(ws, node_id)
    try:
        last_id: Optional[int] = None
        while True:
            async with AsyncSessionLocal() as db:
                if last_id is None:
                    q = (select(Reading).where(Reading.node_id == node_id)
                         .order_by(desc(Reading.id)).limit(1))
                else:
                    q = (select(Reading).where(Reading.node_id == node_id, Reading.id > last_id)
                         .order_by(asc(Reading.id)).limit(MAX_PER_POLL))
                rows = (await db.execute(q)).scalars().all()

            for reading in rows:
                await ws.send_json(reading_to_dict(reading))
                last_id = reading.id
            if last_id is None:
                last_id = 0  # nothing stored yet: stream from the first packet

            # Fetch again at once if this poll was a full batch (catching up).
            if len(rows) < MAX_PER_POLL:
                await asyncio.sleep(POLL_SECONDS)
    except WebSocketDisconnect:
        manager.disconnect(ws, node_id)
        logger.info("WS disconnected: node %d", node_id)
    except Exception as e:
        logger.error("WS error: %s", e)
        manager.disconnect(ws, node_id)
