#include<filewriter.hpp>

FileWriter::FileWriter(const std::string& fileName){
    file.open(fileName, std::ios::out | std::ios::binary);

    if(!file.is_open()){
        throw std::runtime_error("Unable to open file");
    }
}

bool FileWriter::write(const char* bytes, std::size_t size) {
    file.write(bytes, size);

    return static_cast<bool>(file);
}

FileWriter::~FileWriter() {
    if (file.is_open()) {
        file.close();
    }
}