# Stage 1: Build the React frontend
FROM node:20-alpine AS frontend-build
WORKDIR /frontend
COPY frontend/package*.json ./
RUN npm ci
COPY frontend/ ./
# We don't have the final VITE_API_URL yet, but we can use relative paths if we serve it from the same domain
RUN npm run build

# Stage 2: Build the FastAPI backend and serve everything
FROM python:3.11-slim
WORKDIR /app

# No apt packages needed: asyncpg and psycopg2-binary ship prebuilt wheels.
ENV PYTHONDONTWRITEBYTECODE=1 PYTHONUNBUFFERED=1

# Install backend dependencies
COPY backend/requirements.txt .
RUN pip install --no-cache-dir -r requirements.txt

# Copy backend code
COPY backend/ .

# Copy built frontend static files into the backend folder
COPY --from=frontend-build /frontend/dist /app/static

EXPOSE 8000
CMD uvicorn app.main:app --host 0.0.0.0 --port ${PORT:-8000}
