#!/usr/bin/env bash
set -euo pipefail

NETWORK="sis-test-network"
VOLUME="sis-test-data"
DATABASE="sis-test-postgres"
IMAGE="sis-app:test"
DB_NAME="sis_test"
DB_USER="sis_test"
DB_PASSWORD="sis_test_password"

cleanup() {
    docker rm -f "$DATABASE" >/dev/null 2>&1 || true
    docker volume rm "$VOLUME" >/dev/null 2>&1 || true
    docker network rm "$NETWORK" >/dev/null 2>&1 || true
}
trap cleanup EXIT

cleanup
docker network create "$NETWORK" >/dev/null
docker volume create "$VOLUME" >/dev/null
docker run -d \
    --name "$DATABASE" \
    --network "$NETWORK" \
    --volume "$VOLUME:/var/lib/postgresql/data" \
    --env POSTGRES_DB="$DB_NAME" \
    --env POSTGRES_USER="$DB_USER" \
    --env POSTGRES_PASSWORD="$DB_PASSWORD" \
    postgres:16-alpine >/dev/null

ready=false
for _ in {1..30}; do
    if docker exec "$DATABASE" pg_isready -U "$DB_USER" -d "$DB_NAME" \
        >/dev/null 2>&1; then
        ready=true
        break
    fi
    sleep 2
done

if [[ "$ready" != "true" ]]; then
    docker logs "$DATABASE"
    echo "Test PostgreSQL did not become ready."
    exit 1
fi

docker build -t "$IMAGE" .

run_app() {
    local input="$1"
    printf '%b' "$input" |
        docker run --rm --interactive \
            --network "$NETWORK" \
            --env DB_HOST="$DATABASE" \
            --env DB_PORT=5432 \
            --env POSTGRES_DB="$DB_NAME" \
            --env POSTGRES_USER="$DB_USER" \
            --env POSTGRES_PASSWORD="$DB_PASSWORD" \
            "$IMAGE" 2>&1
}

output="$(run_app '1\n990001\nIntegration\nTest\nComputer Science\nintegration@example.com\n2\n0\n')"
grep -Fq "Student added." <<< "$output"
grep -Fq "990001 | Integration Test | Computer Science | integration@example.com" <<< "$output"

output="$(run_app '3\n990001\nUpdated\nStudent\nMathematics\nupdated@example.com\n2\n0\n')"
grep -Fq "Student updated." <<< "$output"
grep -Fq "990001 | Updated Student | Mathematics | updated@example.com" <<< "$output"

output="$(run_app '4\n990001\n0\n')"
grep -Fq "Student deleted." <<< "$output"

echo "Database integration checks passed."
