#pragma once

#include<fstream>
#include<string>
#include<stdexcept>

class FileWriter {
    private:
        std::ofstream file;

    public:
        FileWriter(const std::string& fileName);

        bool write(const char* bytes, std::size_t size);
        ~FileWriter();
};