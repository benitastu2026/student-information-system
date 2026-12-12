#!/usr/bin/env bash
set -euo pipefail

for container in sis-app sis-postgres; do
    if docker container inspect "$container" >/dev/null 2>&1 &&
       [[ "$(docker inspect -f '{{.State.Running}}' "$container")" == "true" ]]; then
        docker stop "$container" >/dev/null
        echo "Stopped $container."
    else
        echo "$container is already stopped or does not exist."
    fi
done
