#pragma once
#include "Analyzer.h"
#include <vector>
#include <string>
#include <cstdint>

struct FileSignature {
    std::string name;
    std::vector<uint8_t> magic;
    size_t offset; // magic bytes offset within header
};

struct DetectedFile {
    std::string type;
    size_t offset;
};

class SignatureScanner : public Analyzer {
public:
    SignatureScanner();

    void analyze(const FirmwareFile& file) override;
    std::string getName() const override;
    std::string getResult() const override;

    const std::vector<DetectedFile>& getDetectedFiles() const;
    const std::string& getHeaderType() const;

private:
    std::vector<FileSignature> signatures;
    std::vector<DetectedFile> detectedFiles;
    std::string headerType;

    void initSignatures();
    bool matchSignature(const std::vector<uint8_t>& data, size_t pos,
                        const FileSignature& sig) const;
};
