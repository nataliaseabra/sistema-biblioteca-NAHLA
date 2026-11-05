#include "Conversor_Data.hpp"

#include <ctime>
#include <sstream>
#include <iomanip>

std::chrono::system_clock::time_point Conversor_Data::converterStringParaData(const std::string& data) {
    std::tm tm = {};
    std::istringstream ss(data);

    ss >> std::get_time(&tm, "%Y-%m-%d %H:%M:%S");

    std::time_t tempo = std::mktime(&tm);

    return std::chrono::system_clock::from_time_t(tempo);
}

std::string Conversor_Data::converterDataParaString(std::chrono::system_clock::time_point data) {

    std::time_t tempo = std::chrono::system_clock::to_time_t(data);

    std::tm* data_convertida = std::localtime(&tempo);

    std::ostringstream ss;

    ss << std::put_time(data_convertida, "%Y-%m-%d %H:%M:%S");

    return ss.str();
}