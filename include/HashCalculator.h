#pragma once
#include "Analyzer.h"
#include <string>

class HashCalculator : public Analyzer {
public:
    void analyze(const FirmwareFile& file) override;
    std::string getName() const override;
    std::string getResult() const override;

    const std::string& getMD5() const;
    const std::string& getSHA256() const;

private:
    std::string md5Hash;
    std::string sha256Hash;

    std::string computeMD5(const std::vector<uint8_t>& data) const;
    std::string computeSHA256(const std::vector<uint8_t>& data) const;

    // MD5 helpers
    static uint32_t leftRotate(uint32_t x, uint32_t n);

    // SHA256 helpers
    static uint32_t rotr(uint32_t x, uint32_t n);
    static uint32_t ch(uint32_t e, uint32_t f, uint32_t g);
    static uint32_t maj(uint32_t a, uint32_t b, uint32_t c);
    static uint32_t ep0(uint32_t a);
    static uint32_t ep1(uint32_t e);
    static uint32_t sig0(uint32_t x);
    static uint32_t sig1(uint32_t x);
};
