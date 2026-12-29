#include "servo_control.hpp"
#include "SCSerial.h"

#include <utility>
#include <unistd.h>

ServoControl::ServoControl(std::string port, unsigned int tx_gpio,
                           unsigned int rx_gpio)
    : port_(std::move(port)), tx_gpio_(tx_gpio), rx_gpio_(rx_gpio) {}

std::vector<ServoControl::ServoInfo> ServoControl::scan(
    const BaudrateCallback& on_baudrate,
    const ServoCallback& on_servo)
{
    std::vector<ServoInfo> servos;

    for (int baudrate : BAUDRATES) {
        // ST and CF use the same SCS ping protocol.
        SCSerial serial;

        if (!serial.begin(baudrate, port_.c_str(), tx_gpio_, rx_gpio_)) {
            if (on_baudrate) {
                on_baudrate(baudrate, false);
            }
            continue;
        }

        // The supplied SDK exposes end(), not a serial-owning destructor.
        try {
            if (on_baudrate) {
                on_baudrate(baudrate, true);
            }

            // 254 is the broadcast ID; 255 is reserved.
            for (int id = 0; id <= 253; ++id) {
                if (serial.Ping(static_cast<u8>(id)) >= 0) {
                    ServoInfo info{id, baudrate};
                    servos.push_back(info);

                    if (on_servo) {
                        on_servo(info);
                    }
                }
                
            }
            sleep(100);
        } catch (...) {
            serial.end();
            throw;
        }

        serial.end();
    }

    return servos;
}
