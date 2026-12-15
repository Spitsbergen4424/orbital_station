#include "persistence/StationLoader.h"
#include "persistence/FileValidator.h"
#include <fstream>
#include <iterator>
#include <sstream>
#include <stdexcept>
StationMemento StationLoader::load(const std::string& filename) const {
    if(!FileValidator::validate(filename)) throw std::runtime_error("Файл повреждён или имеет неподдерживаемый формат");
    std::ifstream file(filename,std::ios::binary); if(!file) throw std::runtime_error("Не удалось открыть файл: "+filename);
    std::string all((std::istreambuf_iterator<char>(file)),{}); if(!file.good()&&!file.eof()) throw std::runtime_error("Ошибка чтения файла");
    std::istringstream in(all); std::string line;
    for(int i=0;i<3;++i) if(!std::getline(in,line)) throw std::runtime_error("Неполный заголовок сохранения");
    return StationMemento::deserialize(std::string((std::istreambuf_iterator<char>(in)),{}));
}
