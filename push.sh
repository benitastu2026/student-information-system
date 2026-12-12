#!/usr/bin/env bash
set -euo pipefail

read -r -p "Docker Hub username: " username
if [[ -z "$username" ]]; then
    echo "A Docker Hub username is required."
    exit 1
fi

image="$username/student-information-system"
docker build -t "$image:latest" .
docker login
docker push "$image:latest"
echo "Published $image:latest"
