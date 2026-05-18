#include <iostream>
#include <string>
#include "FirmwareAnalysisTool.h"

static void printUsage(const char* prog) {
    std::cout << "Usage: " << prog << " <firmware_file> [output_report]\n"
              << "  firmware_file   : path to the binary file to analyze\n"
              << "  output_report   : (optional) save report to this file\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }

    std::string inputFile  = argv[1];
    std::string outputFile = (argc >= 3) ? argv[2] : "";

    FirmwareAnalysisTool tool;

    if (!tool.loadFile(inputFile)) {
        return 1;
    }

    tool.runAll();
    tool.printReport();

    if (!outputFile.empty()) {
        tool.saveReport(outputFile);
    }

    return 0;
}
