#include "sensor.hpp"

#include <fstream>
#include <stdexcept>
#include <utility>

Sensor::Sensor(std::filesystem::path device_path) : device_path_(std::move(device_path))
{
    if (!std::filesystem::exists(device_path_ / "in_temp_input"))
        throw std::runtime_error("Temperature sensor not found");
}

double Sensor::read_temperature() const
{
    return read(device_path_ / "in_temp_input") / 1000.0;
}

double Sensor::read_humidity() const
{
    return read(device_path_ / "in_humidityrelative_input") /1000.0;
}

double Sensor::read(const std::filesystem::path& path) const
{
    std::ifstream file(path);

    double value{};

    if (!(file >> value))
        throw std::runtime_error("Cannot read " + path.string());

    return value;
}