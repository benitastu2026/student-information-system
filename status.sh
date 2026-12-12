#!/usr/bin/env bash
set -euo pipefail

for container in sis-app sis-postgres; do
    if docker container inspect "$container" >/dev/null 2>&1; then
        state="$(docker inspect -f '{{.State.Status}}' "$container")"
        echo "$container: $state"
        if [[ "$container" == "sis-postgres" && "$state" == "running" ]]; then
            if docker exec "$container" pg_isready >/dev/null 2>&1; then
                echo "PostgreSQL readiness: ready"
            else
                echo "PostgreSQL readiness: not ready"
            fi
        fi
    else
        echo "$container: missing"
    fi
done

for resource in "network sis-network" "volume sis-postgres-data" "volume sis-app-logs"; do
    read -r kind name <<< "$resource"
    if docker "$kind" inspect "$name" >/dev/null 2>&1; then
        echo "$kind $name: present"
    else
        echo "$kind $name: missing"
    fi
done
