#pragma once

#include <filesystem>

class Sensor 
{
public:
    explicit Sensor(std::filesystem::path device_path);  

    double read_temperature() const; 
    double read_humidity() const;
   
private:
    double read(const std::filesystem::path& path) const;

    std::filesystem::path device_path_;
};