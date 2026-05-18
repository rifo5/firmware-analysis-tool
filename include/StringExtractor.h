#pragma once
#include "Analyzer.h"
#include <vector>

class StringExtractor : public Analyzer {
public:
    explicit StringExtractor(size_t minLength = 4);

    void analyze(const FirmwareFile& file) override;
    std::string getName() const override;
    std::string getResult() const override;

    const std::vector<std::string>& getStrings() const;

private:
    size_t minLength;
    std::vector<std::string> strings;
};
