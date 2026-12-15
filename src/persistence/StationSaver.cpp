#include "persistence/StationSaver.h"
#include "persistence/StationMemento.h"
#include "persistence/FileValidator.h"
#include "command_center/CommandCenter.h"
#include "logging/LoggingProxy.h"
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
void StationSaver::save(const CommandCenter& center,const std::string& filename) const {
    if(filename.empty()) throw std::invalid_argument("Не указано имя файла сохранения");
    const std::string body=center.createMemento().serialize();
    std::ostringstream crc; crc<<std::hex<<std::uppercase<<std::setw(8)<<std::setfill('0')<<FileValidator::calculateCRC32(body);
    std::ofstream file(filename,std::ios::binary|std::ios::trunc);
    if(!file) throw std::runtime_error("Не удалось открыть файл: "+filename);
    file<<"STATION_SAVE_V1\nVERSION 1\nCRC32 "<<crc.str()<<'\n'<<body;
    file.flush(); if(!file) throw std::runtime_error("Ошибка записи файла: "+filename);
    file.close(); if(file.fail()) throw std::runtime_error("Ошибка закрытия файла: "+filename);
    LoggingProxy::globalLog("SAVE","Состояние станции сохранено в "+filename);
}
