#include "EntropyAnalyzer.h"
#include <cmath>
#include <sstream>
#include <iomanip>

EntropyAnalyzer::EntropyAnalyzer(size_t blockSize)
    : blockSize(blockSize), overallEntropy(0.0) {}

double EntropyAnalyzer::calculateEntropy(const uint8_t* data, size_t len) const {
    if (len == 0) return 0.0;

    size_t freq[256] = {};
    for (size_t i = 0; i < len; ++i) {
        freq[data[i]]++;
    }

    double entropy = 0.0;
    for (int i = 0; i < 256; ++i) {
        if (freq[i] > 0) {
            double p = static_cast<double>(freq[i]) / len;
            entropy -= p * std::log2(p);
        }
    }
    return entropy;
}

void EntropyAnalyzer::analyze(const FirmwareFile& file) {
    blocks.clear();
    const auto& bytes = file.getBytes();
    if (bytes.empty()) {
        overallEntropy = 0.0;
        return;
    }

    overallEntropy = calculateEntropy(bytes.data(), bytes.size());

    for (size_t offset = 0; offset < bytes.size(); offset += blockSize) {
        size_t len = (offset + blockSize <= bytes.size()) ? blockSize : bytes.size() - offset;
        double e = calculateEntropy(bytes.data() + offset, len);
        blocks.push_back({offset, len, e});
    }
}

std::string EntropyAnalyzer::getName() const {
    return "Entropy Analyzer";
}

std::string EntropyAnalyzer::getResult() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(4);
    oss << "Overall entropy: " << overallEntropy << " bits/byte\n";

    if (overallEntropy > 7.2) {
        oss << "  -> HIGH entropy: file may be encrypted or compressed.\n";
    } else if (overallEntropy > 5.0) {
        oss << "  -> MEDIUM entropy: mixed content.\n";
    } else {
        oss << "  -> LOW entropy: mostly plain data.\n";
    }

    oss << "\nBlock entropy (" << blockSize << " bytes/block):\n";
    for (const auto& b : blocks) {
        oss << "  Offset 0x" << std::hex << std::setw(8) << std::setfill('0') << b.offset
            << std::dec << " | entropy: " << std::setprecision(4) << b.entropy;
        if (b.entropy > 7.2) oss << " [ENCRYPTED/COMPRESSED]";
        oss << "\n";
    }
    return oss.str();
}

double EntropyAnalyzer::getOverallEntropy() const {
    return overallEntropy;
}

const std::vector<EntropyBlock>& EntropyAnalyzer::getBlocks() const {
    return blocks;
}
