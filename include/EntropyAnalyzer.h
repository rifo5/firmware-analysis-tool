#pragma once
#include "Analyzer.h"
#include <vector>

struct EntropyBlock {
    size_t offset;
    size_t size;
    double entropy;
};

class EntropyAnalyzer : public Analyzer {
public:
    explicit EntropyAnalyzer(size_t blockSize = 256);

    void analyze(const FirmwareFile& file) override;
    std::string getName() const override;
    std::string getResult() const override;

    double getOverallEntropy() const;
    const std::vector<EntropyBlock>& getBlocks() const;

private:
    size_t blockSize;
    double overallEntropy;
    std::vector<EntropyBlock> blocks;

    double calculateEntropy(const uint8_t* data, size_t len) const;
};
