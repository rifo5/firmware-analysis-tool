#include "SignatureScanner.h"
#include <sstream>
#include <iomanip>

void SignatureScanner::initSignatures() {
    // ELF
    signatures.push_back({"ELF Binary",        {0x7F,0x45,0x4C,0x46}, 0});
    // PE (Windows)
    signatures.push_back({"PE Binary (MZ)",    {0x4D,0x5A}, 0});
    // JPEG
    signatures.push_back({"JPEG Image",        {0xFF,0xD8,0xFF}, 0});
    // PNG
    signatures.push_back({"PNG Image",         {0x89,0x50,0x4E,0x47,0x0D,0x0A,0x1A,0x0A}, 0});
    // ZIP
    signatures.push_back({"ZIP Archive",       {0x50,0x4B,0x03,0x04}, 0});
    // GZIP
    signatures.push_back({"GZip Archive",      {0x1F,0x8B}, 0});
    // SquashFS
    signatures.push_back({"SquashFS",          {0x73,0x71,0x73,0x68}, 0});
    // SquashFS (little-endian v4)
    signatures.push_back({"SquashFS (LE)",     {0x68,0x73,0x71,0x73}, 0});
    // LZMA
    signatures.push_back({"LZMA Stream",       {0x5D,0x00,0x00}, 0});
    // 7-Zip
    signatures.push_back({"7-Zip Archive",     {0x37,0x7A,0xBC,0xAF,0x27,0x1C}, 0});
    // PDF
    signatures.push_back({"PDF Document",      {0x25,0x50,0x44,0x46}, 0});
    // U-Boot image
    signatures.push_back({"U-Boot Image",      {0x27,0x05,0x19,0x56}, 0});
    // BMP
    signatures.push_back({"BMP Image",         {0x42,0x4D}, 0});
    // CramFS
    signatures.push_back({"CramFS",            {0x45,0x3D,0xCD,0x28}, 0});
    // JFFS2
    signatures.push_back({"JFFS2",             {0x85,0x19}, 0});
}

SignatureScanner::SignatureScanner() {
    initSignatures();
}

bool SignatureScanner::matchSignature(const std::vector<uint8_t>& data, size_t pos,
                                      const FileSignature& sig) const {
    if (pos + sig.magic.size() > data.size()) return false;
    for (size_t i = 0; i < sig.magic.size(); ++i) {
        if (data[pos + sig.offset + i] != sig.magic[i]) return false;
    }
    return true;
}

void SignatureScanner::analyze(const FirmwareFile& file) {
    detectedFiles.clear();
    headerType = "Unknown";

    const auto& bytes = file.getBytes();
    if (bytes.empty()) return;

    // Detect header type (first bytes of file)
    for (const auto& sig : signatures) {
        if (matchSignature(bytes, 0, sig)) {
            headerType = sig.name;
            break;
        }
    }

    // Scan entire file for embedded files
    for (size_t i = 0; i < bytes.size(); ++i) {
        for (const auto& sig : signatures) {
            if (i + sig.magic.size() <= bytes.size() && matchSignature(bytes, i, sig)) {
                // Skip the header itself (offset 0 already recorded as headerType)
                if (i == 0) continue;
                detectedFiles.push_back({sig.name, i});
                // Jump past the signature to avoid duplicate hits
                i += sig.magic.size() - 1;
                break;
            }
        }
    }
}

std::string SignatureScanner::getName() const {
    return "Signature Scanner";
}

std::string SignatureScanner::getResult() const {
    std::ostringstream oss;
    oss << "Header type: " << headerType << "\n";

    if (detectedFiles.empty()) {
        oss << "No embedded files detected.\n";
    } else {
        oss << "Embedded files found: " << detectedFiles.size() << "\n";
        for (const auto& d : detectedFiles) {
            oss << "  Offset 0x" << std::hex << std::setw(8) << std::setfill('0')
                << d.offset << std::dec << " : " << d.type << "\n";
        }
    }
    return oss.str();
}

const std::vector<DetectedFile>& SignatureScanner::getDetectedFiles() const {
    return detectedFiles;
}

const std::string& SignatureScanner::getHeaderType() const {
    return headerType;
}
