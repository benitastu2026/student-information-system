#!/usr/bin/env bash
set -euo pipefail

echo "This permanently deletes the project database and its data."
read -r -p "Type RESET to continue: " confirmation
if [[ "$confirmation" != "RESET" ]]; then
    echo "Reset cancelled."
    exit 0
fi

docker rm -f sis-app sis-postgres >/dev/null 2>&1 || true
docker volume rm sis-postgres-data sis-app-logs >/dev/null 2>&1 || true
docker network rm sis-network >/dev/null 2>&1 || true
echo "Project containers, volumes, and network removed."
