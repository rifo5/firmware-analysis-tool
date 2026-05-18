#pragma once
#include <string>
#include <vector>
#include <memory>
#include "FirmwareFile.h"
#include "Analyzer.h"
#include "Report.h"

class FirmwareAnalysisTool {
public:
    FirmwareAnalysisTool();

    bool loadFile(const std::string& path);
    void runAll();
    void printReport() const;
    bool saveReport(const std::string& path) const;

private:
    FirmwareFile firmware;
    std::vector<std::unique_ptr<Analyzer>> analyzers;
    Report report;

    void buildReport();
};
