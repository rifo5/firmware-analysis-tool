#pragma once
#include <string>
#include <vector>
#include <cstdint>

class FirmwareFile {
public:
    FirmwareFile();
    virtual ~FirmwareFile();

    bool load(const std::string& path);
    const std::vector<uint8_t>& getBytes() const;
    const std::string& getFilePath() const;
    size_t getSize() const;
    bool isLoaded() const;

private:
    std::string filePath;
    std::vector<uint8_t> data;
    bool loaded;
};
