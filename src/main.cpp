#include "student.hpp"

#include <iostream>
#include <limits>
#include <vector>

namespace {

bool validEmail(const std::string& email) {
    const auto at = email.find('@');
    const auto dot = email.rfind('.');
    return at != std::string::npos &&
           dot != std::string::npos &&
           at > 0 &&
           dot > at + 1 &&
           dot + 1 < email.size();
}

void addStudent(std::vector<Student>& students) {
    Student student;

    std::cout << "Student ID: ";
    if (!(std::cin >> student.id) || student.id <= 0) {
        std::cout << "ID must be a positive number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    for (const auto& existing : students) {
        if (existing.id == student.id) {
            std::cout << "A student with this ID already exists.\n";
            return;
        }
    }

    std::cout << "Name: ";
    std::getline(std::cin, student.name);
    std::cout << "Surname: ";
    std::getline(std::cin, student.surname);
    std::cout << "Department: ";
    std::getline(std::cin, student.department);
    std::cout << "Email: ";
    std::getline(std::cin, student.email);

    if (student.name.empty() || student.surname.empty() ||
        student.department.empty() || !validEmail(student.email)) {
        std::cout << "Enter all required fields and a valid email.\n";
        return;
    }

    students.push_back(student);
    std::cout << "Student added. Data is currently stored in memory only.\n";
}

void listStudents(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students have been added yet.\n";
        return;
    }

    for (const auto& student : students) {
        std::cout << student.id << " | "
                  << student.name << " " << student.surname << " | "
                  << student.department << " | "
                  << student.email << '\n';
    }
}

} // namespace

int main() {
    std::vector<Student> students;

    while (true) {
        std::cout << "\nStudent Information System\n"
                  << "1. Add student\n"
                  << "2. List students\n"
                  << "0. Exit\n"
                  << "Choice: ";

        int choice{};
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                break;
            }
            std::cout << "Please enter a menu number.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 0) {
            break;
        } else if (choice == 1) {
            addStudent(students);
        } else if (choice == 2) {
            listStudents(students);
        } else {
            std::cout << "Unknown menu option.\n";
        }
    }

    return 0;
}
