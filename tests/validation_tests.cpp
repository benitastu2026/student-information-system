#include "validation.hpp"

#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main() {
    const std::vector<std::pair<std::string, bool>> cases{
        {"student@example.com", true},
        {"a.b@university.edu", true},
        {"missing-at.example.com", false},
        {"missing-domain@", false},
        {"@missing-name.com", false},
        {"missing-dot@example", false},
        {"", false},
    };

    int failures = 0;
    for (const auto& testCase : cases) {
        const bool actual = validation::validEmail(testCase.first);
        if (actual != testCase.second) {
            std::cerr << "Email validation failed for: "
                      << testCase.first << '\n';
            ++failures;
        }
    }

    if (failures != 0) {
        std::cerr << failures << " validation case(s) failed.\n";
        return 1;
    }

    std::cout << "All email validation cases passed.\n";
    return 0;
}
