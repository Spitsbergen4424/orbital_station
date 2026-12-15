#pragma once
#include <istream>
#include <string>

class FileValidator {
public:
    static bool validate(const std::string& filename) noexcept;
    static bool validateSignature(std::istream& input);
    static bool validateVersion(std::istream& input);
    static bool validateChecksum(std::istream& input);
    static unsigned int calculateCRC32(const std::string& data) noexcept;
};
