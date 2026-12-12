#include "student.hpp"
#include "validation.hpp"

#include <pqxx/pqxx>

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <ctime>
#include <iomanip>

namespace {

void logEvent(const std::string& message) {
    std::clog << message << '\n';

    try {
        std::filesystem::create_directories("logs");
        std::ofstream logFile("logs/app.log", std::ios::app);
        const std::time_t now = std::time(nullptr);
        const std::tm* localTime = std::localtime(&now);

        if (logFile && localTime != nullptr) {
            logFile << std::put_time(localTime, "%Y-%m-%d %H:%M:%S")
                    << " " << message << '\n';
        }
    } catch (const std::exception&) {
        // Console logging remains available if the log file cannot be written.
    }
}

std::string requiredEnvironmentValue(const char* key) {
    const char* value = std::getenv(key);
    if (value == nullptr || *value == '\0') {
        throw std::runtime_error(std::string("Missing environment variable: ") + key);
    }
    return value;
}

std::string databaseConnectionString() {
    return "host=" + requiredEnvironmentValue("DB_HOST") +
           " port=" + requiredEnvironmentValue("DB_PORT") +
           " dbname=" + requiredEnvironmentValue("POSTGRES_DB") +
           " user=" + requiredEnvironmentValue("POSTGRES_USER") +
           " password=" + requiredEnvironmentValue("POSTGRES_PASSWORD");
}

void createTable(pqxx::connection& connection) {
    pqxx::work transaction(connection);
    transaction.exec(
        "CREATE TABLE IF NOT EXISTS students ("
        "id INTEGER PRIMARY KEY CHECK (id > 0),"
        "name TEXT NOT NULL,"
        "surname TEXT NOT NULL,"
        "department TEXT NOT NULL,"
        "email TEXT NOT NULL UNIQUE"
        ")");
    transaction.commit();
}

std::string readRequiredText(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string value;
        if (!std::getline(std::cin, value)) {
            throw std::runtime_error("Input stream closed.");
        }

        if (value.find_first_not_of(" \t\r\n") != std::string::npos) {
            return value;
        }
        std::cout << "This field cannot be empty.\n";
    }
}

int readPositiveId(const std::string& prompt) {
    while (true) {
        const std::string input = readRequiredText(prompt);
        try {
            std::size_t used = 0;
            const long long value = std::stoll(input, &used);
            if (used == input.size() && value > 0 &&
                value <= std::numeric_limits<int>::max()) {
                return static_cast<int>(value);
            }
        } catch (const std::exception&) {
            // Ask again below.
        }
        std::cout << "Enter a positive whole number.\n";
    }
}


Student readStudentDetails(int id) {
    Student student;
    student.id = id;
    student.name = readRequiredText("Name: ");
    student.surname = readRequiredText("Surname: ");
    student.department = readRequiredText("Department: ");

    while (true) {
        student.email = readRequiredText("Email: ");
        if (validation::validEmail(student.email)) {
            return student;
        }
        std::cout << "Enter a valid email address.\n";
    }
}

int readMenuChoice() {
    std::cout << "\nStudent Information System\n"
              << "1. Add student\n"
              << "2. List students\n"
              << "3. Update student\n"
              << "4. Delete student\n"
              << "0. Exit\n"
              << "Choice: ";

    std::string input;
    if (!std::getline(std::cin, input)) {
        return 0;
    }

    try {
        std::size_t used = 0;
        const int choice = std::stoi(input, &used);
        if (used == input.size()) {
            return choice;
        }
    } catch (const std::exception&) {
        // Report invalid input below.
    }

    std::cout << "Please enter a menu number.\n";
    return -1;
}

void addStudent(pqxx::connection& connection) {
    const int id = readPositiveId("Student ID: ");
    const Student student = readStudentDetails(id);

    pqxx::work transaction(connection);
    transaction.exec_params(
        "INSERT INTO students (id, name, surname, department, email) "
        "VALUES ($1, $2, $3, $4, $5)",
        student.id, student.name, student.surname,
        student.department, student.email);
    transaction.commit();

    std::cout << "Student added.\n";
    logEvent("Student record added.");
}

void listStudents(pqxx::connection& connection) {
    pqxx::work transaction(connection);
    const pqxx::result rows = transaction.exec(
        "SELECT id, name, surname, department, email "
        "FROM students ORDER BY id");
    transaction.commit();

    if (rows.empty()) {
        std::cout << "No students found.\n";
        return;
    }

    for (const auto& row : rows) {
        std::cout << row["id"].as<int>() << " | "
                  << row["name"].as<std::string>() << " "
                  << row["surname"].as<std::string>() << " | "
                  << row["department"].as<std::string>() << " | "
                  << row["email"].as<std::string>() << '\n';
    }
}

bool updateStudent(pqxx::connection& connection, const Student& student) {
    pqxx::work transaction(connection);
    const pqxx::result result = transaction.exec_params(
        "UPDATE students SET name = $2, surname = $3, "
        "department = $4, email = $5 WHERE id = $1",
        student.id, student.name, student.surname,
        student.department, student.email);
    transaction.commit();
    return result.affected_rows() == 1;
}

void updateStudentMenu(pqxx::connection& connection) {
    const int id = readPositiveId("Student ID to update: ");
    const Student student = readStudentDetails(id);

    if (updateStudent(connection, student)) {
        std::cout << "Student updated.\n";
        logEvent("Student record updated.");
    } else {
        std::cout << "Student ID was not found.\n";
    }
}

void deleteStudent(pqxx::connection& connection) {
    const int id = readPositiveId("Student ID to delete: ");

    pqxx::work transaction(connection);
    const pqxx::result result = transaction.exec_params(
        "DELETE FROM students WHERE id = $1", id);
    transaction.commit();

    if (result.affected_rows() == 1) {
        std::cout << "Student deleted.\n";
        logEvent("Student record deleted.");
    } else {
        std::cout << "Student ID was not found.\n";
    }
}

} // namespace

int main() {
    try {
        pqxx::connection connection(databaseConnectionString());
        createTable(connection);
        logEvent("Student Information System started.");

        while (true) {
            const int choice = readMenuChoice();
            if (choice == 0) {
                break;
            }

            try {
                switch (choice) {
                    case 1:
                        addStudent(connection);
                        break;
                    case 2:
                        listStudents(connection);
                        break;
                    case 3:
                        updateStudentMenu(connection);
                        break;
                    case 4:
                        deleteStudent(connection);
                        break;
                    case -1:
                        break;
                    default:
                        std::cout << "Unknown menu option.\n";
                        break;
                }
            } catch (const std::exception& error) {
                std::cerr << "Operation failed: " << error.what() << '\n';
                logEvent("A database operation failed.");
            }
        }

        logEvent("Student Information System stopped.");
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Application could not start: " << error.what() << '\n';
        logEvent("Application startup failed.");
        return 1;
    }
}
