import { useState, useEffect } from 'react';
import AppNavbar from '../components/AppNavbar';
import PageHeader from '../components/ui/PageHeader';
import EventLogTable from '../components/EventLogTable';
import { api } from '../utils/api';

export default function EventLog() {
  const [events, setEvents] = useState([]);
  const [nodes, setNodes] = useState([]);
  const [selectedNode, setSelectedNode] = useState('');
  const [loading, setLoading] = useState(true);

  useEffect(() => {
    api.getNodes().then((d) => setNodes(Array.isArray(d) ? d : []));
  }, []);

  useEffect(() => {
    let isMounted = true;
    api.getEvents({ node_id: selectedNode || undefined, limit: 200 })
      .then((d) => {
        if (isMounted) setEvents(Array.isArray(d) ? d : []);
      })
      .finally(() => {
        if (isMounted) setLoading(false);
      });
    return () => {
      isMounted = false;
    };
  }, [selectedNode]);

  return (
    <div className="min-h-screen bg-transparent text-slate-900 flex flex-col font-sans selection:bg-violet-100 selection:text-violet-900">
      <AppNavbar nodes={nodes} />

      <main className="flex-1 max-w-[1780px] w-full mx-auto px-4 py-4 space-y-4">
        {/* Header Ribbon */}
        <PageHeader
          eyebrow="Actions log"
          title="Every action the cloud took"
          description="Each dispatched or stood-down action with its source class, PM10 and the rule that fired. Actions are logged for the responsible agency; no device is switched."
          actions={(
            <>
              <select className="tech-select text-xs" value={selectedNode} onChange={(e) => setSelectedNode(e.target.value)}>
                <option value="">All nodes</option>
                {nodes.map((n) => <option key={n.id} value={n.id}>{n.name}</option>)}
              </select>
            </>
          )}
        />

        {/* Table Container */}
        {loading ? (
          <div className="tech-card p-12 text-center text-slate-400 font-mono text-xs bg-white/80 backdrop-blur-xl border border-slate-200/80 rounded-2xl">
            Loading mitigation ledger from backend database...
          </div>
        ) : (
          <div className="tech-card p-4 bg-white/80 backdrop-blur-xl border border-slate-200/80 rounded-2xl shadow-[0_8px_30px_rgb(0,0,0,0.03)]">
            <EventLogTable
              nodes={nodes}
              events={events}
              onExport={() => api.exportCSV(selectedNode || undefined)}
            />
          </div>
        )}
      </main>
    </div>
  );
}
