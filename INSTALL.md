# Installation Guide

## Requirements

- Git
- Docker Desktop with WSL 2 integration on Windows, or Docker Engine on Linux
- A terminal with Bash

Docker Compose is not used.

## Install and configure

1. Clone the repository and enter the project directory:

   ```bash
   git clone https://github.com/benitastu2026/student-information-system.git
   cd student-information-system
   ```

2. Create your local environment file:

   ```bash
   cp .env.example .env
   ```

3. Edit `.env` and set a private local PostgreSQL password. Do not commit or share this file.

4. Start the database and application:

   ```bash
   ./start.sh
   ```

   The script creates the Docker network and persistent database volume if needed, starts PostgreSQL, waits for database readiness, and launches the application.

## Useful commands

- Check container state: `./status.sh`
- Stop the application and database containers: `./stop.sh`
- Remove the project database volume and reset its data: `./reset.sh` (this permanently deletes saved student records)

## Run checks

For a native build, install CMake, a C++17 compiler, and the PostgreSQL/libpqxx development packages, then run:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./tests/integration.sh
```

The integration script needs Docker running. Shell scripts can be checked with `shellcheck start.sh stop.sh reset.sh status.sh push.sh tests/integration.sh`.

## Publish the application image

Sign in to Docker Hub with `docker login`, then run `./push.sh`. The script builds and publishes `benitastu2026/student-information-system:latest`.
