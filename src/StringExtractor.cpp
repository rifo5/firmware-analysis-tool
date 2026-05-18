#include "StringExtractor.h"
#include <sstream>
#include <cctype>

StringExtractor::StringExtractor(size_t minLength) : minLength(minLength) {}

void StringExtractor::analyze(const FirmwareFile& file) {
    strings.clear();
    const auto& bytes = file.getBytes();
    std::string current;

    for (size_t i = 0; i < bytes.size(); ++i) {
        uint8_t b = bytes[i];
        if (b >= 0x20 && b < 0x7F) {
            current += static_cast<char>(b);
        } else {
            if (current.size() >= minLength) {
                strings.push_back(current);
            }
            current.clear();
        }
    }
    if (current.size() >= minLength) {
        strings.push_back(current);
    }
}

std::string StringExtractor::getName() const {
    return "String Extractor";
}

std::string StringExtractor::getResult() const {
    if (strings.empty()) {
        return "No printable strings found.\n";
    }

    std::ostringstream oss;
    oss << "Found " << strings.size() << " strings (min length=" << minLength << "):\n";
    size_t limit = strings.size() < 100 ? strings.size() : 100;
    for (size_t i = 0; i < limit; ++i) {
        oss << "  [" << i + 1 << "] " << strings[i] << "\n";
    }
    if (strings.size() > 100) {
        oss << "  ... (" << strings.size() - 100 << " more strings)\n";
    }
    return oss.str();
}

const std::vector<std::string>& StringExtractor::getStrings() const {
    return strings;
}
