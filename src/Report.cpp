#include "Report.h"
#include <iostream>
#include <fstream>
#include <sstream>

void Report::addSection(const std::string& title, const std::string& content) {
    sections.push_back({title, content});
}

std::string Report::buildReport() const {
    std::ostringstream oss;
    oss << "======================================================\n";
    oss << "          FIRMWARE ANALYSIS TOOL - REPORT             \n";
    oss << "======================================================\n\n";
    for (const auto& s : sections) {
        oss << "------------------------------------------------------\n";
        oss << "  " << s.title << "\n";
        oss << "------------------------------------------------------\n";
        oss << s.content << "\n";
    }
    oss << "======================================================\n";
    oss << "                    END OF REPORT                     \n";
    oss << "======================================================\n";
    return oss.str();
}

void Report::print() const {
    std::cout << buildReport();
}

bool Report::saveToFile(const std::string& path) const {
    std::ofstream out(path);
    if (!out.is_open()) return false;
    out << buildReport();
    return true;
}
