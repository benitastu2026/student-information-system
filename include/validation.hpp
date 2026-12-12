#pragma once

#include <string>

namespace validation {

inline bool validEmail(const std::string& email) {
    const auto at = email.find('@');
    const auto dot = email.rfind('.');
    return at != std::string::npos &&
           dot != std::string::npos &&
           at > 0 &&
           dot > at + 1 &&
           dot + 1 < email.size();
}

} // namespace validation
