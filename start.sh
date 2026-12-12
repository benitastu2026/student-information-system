#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ENV_FILE="$ROOT_DIR/.env"
NETWORK_NAME="sis-network"
DB_VOLUME="sis-postgres-data"
LOG_VOLUME="sis-app-logs"
DB_CONTAINER="sis-postgres"
APP_CONTAINER="sis-app"
APP_IMAGE="sis-app:local"

if [[ ! -f "$ENV_FILE" ]]; then
    echo "Missing .env file."
    exit 1
fi

set -a
# shellcheck disable=SC1090
source "$ENV_FILE"
set +a

: "${POSTGRES_DB:?Missing POSTGRES_DB in .env}"
: "${POSTGRES_USER:?Missing POSTGRES_USER in .env}"
: "${POSTGRES_PASSWORD:?Missing POSTGRES_PASSWORD in .env}"

docker network inspect "$NETWORK_NAME" >/dev/null 2>&1 ||
    docker network create "$NETWORK_NAME" >/dev/null
docker volume inspect "$DB_VOLUME" >/dev/null 2>&1 ||
    docker volume create "$DB_VOLUME" >/dev/null
docker volume inspect "$LOG_VOLUME" >/dev/null 2>&1 ||
    docker volume create "$LOG_VOLUME" >/dev/null

if ! docker container inspect "$DB_CONTAINER" >/dev/null 2>&1; then
    docker run -d \
        --name "$DB_CONTAINER" \
        --network "$NETWORK_NAME" \
        --restart unless-stopped \
        --publish 127.0.0.1:5432:5432 \
        --volume "$DB_VOLUME:/var/lib/postgresql/data" \
        --env POSTGRES_DB="$POSTGRES_DB" \
        --env POSTGRES_USER="$POSTGRES_USER" \
        --env POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
        postgres:16-alpine >/dev/null
elif [[ "$(docker inspect -f '{{.State.Running}}' "$DB_CONTAINER")" != "true" ]]; then
    docker start "$DB_CONTAINER" >/dev/null
fi

for attempt in {1..30}; do
    if docker exec "$DB_CONTAINER" \
        pg_isready --username "$POSTGRES_USER" --dbname "$POSTGRES_DB" \
        >/dev/null 2>&1; then
        echo "PostgreSQL is ready."
        break
    fi
    echo "Waiting for PostgreSQL ($attempt/30)..."
    sleep 2
done

if ! docker exec "$DB_CONTAINER" \
    pg_isready --username "$POSTGRES_USER" --dbname "$POSTGRES_DB" \
    >/dev/null 2>&1; then
    echo "PostgreSQL did not become ready."
    docker logs --tail 30 "$DB_CONTAINER"
    exit 1
fi

if docker container inspect "$APP_CONTAINER" >/dev/null 2>&1; then
    echo "The application container is already running."
    exit 1
fi

docker build -t "$APP_IMAGE" "$ROOT_DIR"
echo "Starting Student Information System. Choose 0 to exit."
docker run --rm --interactive --tty \
    --name "$APP_CONTAINER" \
    --network "$NETWORK_NAME" \
    --env-file "$ENV_FILE" \
    --volume "$LOG_VOLUME:/app/logs" \
    "$APP_IMAGE"
