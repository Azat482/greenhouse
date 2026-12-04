#include "motor.hpp"

#include <algorithm>
#include <fstream>
#include <stdexcept>
#include <thread>
#include <chrono>
#include <cmath>

Motor::Motor(
    std::filesystem::path chip_path,
    unsigned int channel,
    std::uint32_t period_ns,
    std::uint32_t min_pulse_ns,
    std::uint32_t max_pulse_ns
) : 
    pwm_path_(chip_path / ("pwm" + std::to_string(channel))),
    min_pulse_ns_(min_pulse_ns),
    max_pulse_ns_(max_pulse_ns)
{
    if (min_pulse_ns > max_pulse_ns || max_pulse_ns > period_ns) 
    {
        throw std::invalid_argument("Invalid PWM parameters");
    }

    if (!std::filesystem::exists(pwm_path_))
    {
        write(chip_path / "export", channel);

        for (int i = 0; i < 100; ++i)
        {
            if (std::filesystem::exists(pwm_path_ / "enable"))
                break;

            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }

    disable();

    write(pwm_path_ / "duty_cycle", 0);
    write(pwm_path_ / "period", period_ns);

    set_position(0.0);
    enable();
}

Motor::~Motor()
{
    try 
    {
        disable();
    } 
    catch (...) 
    {}
}

void Motor::set_position(double percent)
{
    if (!std::isfinite(percent))
        throw std::invalid_argument("Invalid motor position");

    percent = std::clamp(percent, 0.0, 100.0);

    const auto pulse = static_cast<std::uint32_t>(min_pulse_ns_ + (max_pulse_ns_ - min_pulse_ns_) * percent / 100.0);

    std::ifstream file(pwm_path_ / "duty_cycle");
    std::uint32_t current{};
    if (!(file >> current))
        throw std::runtime_error("Cannot read PWM duty cycle");

    if (current == 0)
    {
        write(pwm_path_ / "duty_cycle", pulse);
        return;
    }

    const auto step = std::max<std::uint32_t>(1, (max_pulse_ns_ - min_pulse_ns_) / 100);
    while (current != pulse)
    {
        const auto next = current < pulse ? current + std::min(step, pulse - current) : current - std::min(step, current - pulse);

        write(pwm_path_ / "duty_cycle", next);
        current = next;
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
}

void Motor::enable()
{
    write(pwm_path_ / "enable", 1);
}

void Motor::disable()
{
    write(pwm_path_ / "enable", 0);
}

void Motor::write(
    const std::filesystem::path& path,
    std::uint32_t value
)
{
    std::ofstream file(path);

    if (!file)
    {
        throw std::runtime_error("Cannot open " + path.string());
    }

    file << value;
    file.flush();

    if (!file)
        throw std::runtime_error("Cannot write to " + path.string());
}
