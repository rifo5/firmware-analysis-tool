#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Analyzer.h"

class Report {
public:
    void addSection(const std::string& title, const std::string& content);
    void print() const;
    bool saveToFile(const std::string& path) const;

private:
    struct Section {
        std::string title;
        std::string content;
    };
    std::vector<Section> sections;

    std::string buildReport() const;
};
