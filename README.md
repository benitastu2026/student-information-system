# Student Information System

A C++17 command-line application for managing student records in PostgreSQL. The project runs the database and application in Docker containers managed by Bash scripts; Docker Compose is not used.

## Features

- Create, list, update, and delete student records
- PostgreSQL storage with a transaction for database operations
- Positive ID, required-field, and email validation
- Console and file logging
- Docker-based application and PostgreSQL containers
- Unit and PostgreSQL integration checks, ShellCheck, and GitHub Actions CI

## Quick start

1. Install Docker and Git. On Windows, enable Docker Desktop's WSL 2 integration.
2. Copy the sample configuration and set a local database password in <code>.env</code>:

   ~~~bash
   cp .env.example .env
   ~~~

3. Start the system:

   ~~~bash
   ./start.sh
   ~~~

See [INSTALL.md](INSTALL.md) for setup, tests, and image publishing. See [MANUAL.md](MANUAL.md) for menu instructions and troubleshooting.

## Docker Hub image

Public image: [benitastu2026/student-information-system](https://hub.docker.com/r/benitastu2026/student-information-system)

~~~bash
docker pull benitastu2026/student-information-system:latest
~~~

## Container scripts

- <code>./start.sh</code> starts PostgreSQL, waits for readiness, builds the app image, and launches the CLI.
- <code>./status.sh</code> displays container status.
- <code>./stop.sh</code> stops project containers while keeping database data.
- <code>./reset.sh</code> removes project containers and database data after confirmation.
- <code>./push.sh</code> builds and publishes the application image to Docker Hub.

## Tests

~~~bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./tests/integration.sh
~~~

The PostgreSQL integration checks require Docker to be running. GitHub Actions runs the build, tests, and shell checks.
