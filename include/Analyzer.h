#pragma once
#include <string>
#include "FirmwareFile.h"

class Analyzer {
public:
    virtual ~Analyzer() = default;
    virtual void analyze(const FirmwareFile& file) = 0;
    virtual std::string getName() const = 0;
    virtual std::string getResult() const = 0;
};
