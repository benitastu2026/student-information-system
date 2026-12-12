# User Manual

## Start the system

From the repository directory, run:

```bash
./start.sh
```

The script starts PostgreSQL in Docker, waits until it accepts connections, builds the application image, then opens the interactive menu. The student database persists in a Docker volume when containers are stopped.

## Menu

- `1. Add student`: enter a positive student ID, name, surname, department, and email address. The ID must be unique and the email must be valid.
- `2. List students`: display all saved student records, ordered by ID.
- `3. Update student`: enter the ID to update, then enter the student's name, surname, department, and email.
- `4. Delete student`: enter the ID of the record to remove.
- `0. Exit`: close the application.

The program asks again when required input is blank, an ID is invalid, or an email address is malformed. Database errors are shown in the terminal and logged.

## Logs and database

Application events are written to the console and to `logs/app.log` inside the app's persistent Docker log volume. PostgreSQL stores student records in the `students` table. Each create, update, or delete operation uses a database transaction. Student IDs must be positive and email addresses are unique.

## Container commands

- `./status.sh` shows whether the database and application containers are running.
- `./stop.sh` stops the project containers; saved student data remains in the database volume.
- `./reset.sh` asks for confirmation, then removes the database volume and its saved records. This cannot be undone.

## Troubleshooting

- If Docker reports a permission or connection error, start Docker Desktop (or the Docker Engine service) and retry.
- If the database does not become ready, inspect its output with `docker logs sis-postgres`.
- If the app reports missing environment variables, confirm that `.env` exists and contains the values from `.env.example`.
- If a student ID or email is already in use, choose a different ID or email.
