#include "motor.hpp"
#include "sensor.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <thread>
#include <exception>
#include <syslog.h>

using namespace std::chrono_literals;

int main()
{
    openlog("greenhouse", LOG_PID | LOG_NDELAY | LOG_PERROR, LOG_DAEMON);

    try 
    {
        Motor motor("/sys/class/pwm/pwmchip0", 0); 
        Sensor sensor("/sys/bus/iio/devices/iio:device0");  
        
        syslog(LOG_INFO, "Greenhouse controller started");

        while(true)
        {
            try 
            {
                const auto first = sensor.read_temperature();
                std::this_thread::sleep_for(2s);
                const auto second = sensor.read_temperature();

                if (std::isfinite(first) && std::isfinite(second) && std::abs(first - second) <= 0.5)
                {
                    const auto temperature = (first + second) / 2.0;
                    const auto position = std::clamp((temperature - 20.0) * 10.0, 0.0, 100.0);

                    motor.set_position(position);

                    syslog(LOG_INFO, "Temperature: %.1f C | Position: %.1f %%", temperature, position);
                }
                else
                {
                    syslog(LOG_WARNING, "Unstable temperature: %.1f C / %.1f C; position unchanged", first, second);
                }

            } 
            catch (const std::exception& e) 
            {
                syslog(LOG_ERR, "Control error: %s", e.what());
            }

            std::this_thread::sleep_for(2s);
        }

    } 
    catch (const std::exception& e) 
    {
        syslog(LOG_ERR, "Initialization error: %s", e.what());
        return 1;
    }
}
