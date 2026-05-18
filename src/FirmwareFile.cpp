#include "FirmwareFile.h"
#include <fstream>
#include <stdexcept>

FirmwareFile::FirmwareFile() : loaded(false) {}

FirmwareFile::~FirmwareFile() {}

bool FirmwareFile::load(const std::string& path) {
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        return false;
    }

    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    data.resize(static_cast<size_t>(size));
    if (!file.read(reinterpret_cast<char*>(data.data()), size)) {
        return false;
    }

    filePath = path;
    loaded = true;
    return true;
}

const std::vector<uint8_t>& FirmwareFile::getBytes() const {
    return data;
}

const std::string& FirmwareFile::getFilePath() const {
    return filePath;
}

size_t FirmwareFile::getSize() const {
    return data.size();
}

bool FirmwareFile::isLoaded() const {
    return loaded;
}
