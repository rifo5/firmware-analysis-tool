#include "FirmwareAnalysisTool.h"
#include "StringExtractor.h"
#include "EntropyAnalyzer.h"
#include "SignatureScanner.h"
#include "HashCalculator.h"
#include <iostream>
#include <sstream>

FirmwareAnalysisTool::FirmwareAnalysisTool() {
    analyzers.push_back(std::make_unique<SignatureScanner>());
    analyzers.push_back(std::make_unique<StringExtractor>(4));
    analyzers.push_back(std::make_unique<EntropyAnalyzer>(256));
    analyzers.push_back(std::make_unique<HashCalculator>());
}

bool FirmwareAnalysisTool::loadFile(const std::string& path) {
    if (!firmware.load(path)) {
        std::cerr << "[ERROR] Cannot open file: " << path << "\n";
        return false;
    }
    std::cout << "[INFO] Loaded: " << path
              << " (" << firmware.getSize() << " bytes)\n";
    return true;
}

void FirmwareAnalysisTool::runAll() {
    if (!firmware.isLoaded()) {
        std::cerr << "[ERROR] No firmware loaded.\n";
        return;
    }

    std::ostringstream fileInfo;
    fileInfo << "File  : " << firmware.getFilePath() << "\n"
             << "Size  : " << firmware.getSize() << " bytes\n";
    report.addSection("File Information", fileInfo.str());

    for (auto& analyzer : analyzers) {
        std::cout << "[INFO] Running: " << analyzer->getName() << " ...\n";
        analyzer->analyze(firmware);
        report.addSection(analyzer->getName(), analyzer->getResult());
    }
}

void FirmwareAnalysisTool::printReport() const {
    report.print();
}

bool FirmwareAnalysisTool::saveReport(const std::string& path) const {
    if (report.saveToFile(path)) {
        std::cout << "[INFO] Report saved to: " << path << "\n";
        return true;
    }
    std::cerr << "[ERROR] Could not save report to: " << path << "\n";
    return false;
}
