#include "logging/FileLogger.h"

#include <stdexcept>
#include <utility>

FileLogger::FileLogger(const std::string& filename) {
    file_.open(filename, std::ios::app);

    if (!file_.is_open()) {
        throw std::runtime_error(
            "Не удалось открыть файл логирования: " + filename
        );
    }
}

FileLogger::~FileLogger() {
    if (file_.is_open()) {
        file_.close();
    }
}

void FileLogger::write(const std::string& line) {
    if (!file_.is_open()) {
        throw std::runtime_error("Файл логирования закрыт");
    }

    file_ << line << '\n';
    file_.flush();

    if (!file_) {
        throw std::runtime_error("Ошибка записи в файл логирования");
    }
}
