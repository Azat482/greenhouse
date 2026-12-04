#include "motor.hpp"
#include "sensor.hpp"

#include <algorithm>
#include <chrono>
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
                const auto temperature = sensor.read_temperature();

                const auto position = std::clamp((temperature - 20.0) * 10.0, 0.0, 100.0);

                motor.set_position(position);

                syslog(LOG_INFO, "Temperature: %.1f C | Position: %.1f %%", temperature, position);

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
