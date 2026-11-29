#include "motor.hpp"
#include "sensor.hpp"

#include <algorithm>
#include <chrono>
#include <thread>
#include <iostream>
#include <exception>

using namespace std::chrono_literals;

int main()
{
    try 
    {
        Motor motor("/sys/class/pwm/pwmchip0", 0); 
        Sensor sensor("/sys/bus/iio/devices/iio:device0");  
        
        std::cout << "Greenhouse controller started" << std::endl; 

        while(true)
        {
            try 
            {
                const auto temperature = sensor.read_temperature();

                const auto position = std::clamp((temperature - 20.0) * 10.0, 0.0, 100.0);

                motor.set_position(position);

                std::cout << "Temperature: " << temperature << " C" << " | Position: " << position << " %" << std::endl;

            } 
            catch (const std::exception& e) 
            {
                std::cerr << "Control error: " << e.what() << std::endl;
            }

            std::this_thread::sleep_for(2s);
        }

    } 
    catch (const std::exception& e) 
    {
        std::cerr << "Initialization error: "  << e.what() << std::endl;
        return 1;
    }
}