#include "persistence/FileValidator.h"
#include "persistence/StationMemento.h"
#include <fstream>
#include <iomanip>
#include <iterator>
#include <sstream>

unsigned int FileValidator::calculateCRC32(const std::string& data) noexcept {
    unsigned int crc = 0xFFFFFFFFu;
    for (unsigned char byte : data) {
        crc ^= byte;
        for (int bit = 0; bit < 8; ++bit)
            crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
    }
    return crc ^ 0xFFFFFFFFu;
}

bool FileValidator::validateSignature(std::istream& input) {
    std::string signature;
    return static_cast<bool>(std::getline(input, signature)) && signature == "STATION_SAVE_V1";
}

bool FileValidator::validateVersion(std::istream& input) {
    std::string version;
    return static_cast<bool>(std::getline(input, version)) && version == "VERSION 1";
}

bool FileValidator::validateChecksum(std::istream& input) {
    std::string checksumLine;
    if (!std::getline(input, checksumLine) || checksumLine.rfind("CRC32 ", 0) != 0) return false;
    const std::string body((std::istreambuf_iterator<char>(input)), std::istreambuf_iterator<char>());
    std::istringstream checksumStream(checksumLine.substr(6));
    unsigned int stored = 0;
    checksumStream >> std::hex >> stored;
    if (!checksumStream || !checksumStream.eof() || stored != calculateCRC32(body)) return false;
    (void)StationMemento::deserialize(body);
    return true;
}

bool FileValidator::validate(const std::string& filename) noexcept {
    try {
        std::ifstream file(filename, std::ios::binary);
        if (!file) return false;
        if (!validateSignature(file) || !validateVersion(file) || !validateChecksum(file)) return false;
        return true;
    } catch (...) {
        return false;
    }
}
