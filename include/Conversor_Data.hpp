#ifndef CONVERSOR_DATA_HPP
#define CONVERSOR_DATA_HPP

#include <chrono>
#include <string>

class Conversor_Data {
public:
    static std::chrono::system_clock::time_point converterStringParaData(const std::string& data);

    static std::string converterDataParaString(std::chrono::system_clock::time_point data);
};

#endif