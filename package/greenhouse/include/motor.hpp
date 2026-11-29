#pragma once

#include <filesystem>
#include <cstdint>

class Motor 
{
public:
    explicit Motor(
        std::filesystem::path chip_path,
        unsigned int channel,
        std::uint32_t period_ns = 20'000'000,
        std::uint32_t min_pulse_ns = 1'000'000,
        std::uint32_t max_pulse_ns = 2'000'000
    );

    ~Motor();

    Motor(const Motor&) = delete;
    Motor& operator=(const Motor&) = delete;

    void set_position(double percent);
    void enable();
    void disable();

private:
    void write(
        const std::filesystem::path& path,
        std::uint32_t value
    );

    std::filesystem::path pwm_path_;

    std::uint32_t min_pulse_ns_;
    std::uint32_t max_pulse_ns_;
};