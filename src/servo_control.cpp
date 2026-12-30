#include "servo_control.hpp"
#include "SCSerial.h"

#include "SMS_STS.h"
#include <iostream>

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



bool ServoControl::read_states(int id, int baudrate)
{
    SMS_STS servo;

    if (id < 0 || id > 253) {
        std::cerr << "Invalid servo ID\n";
        return false;
    }

    if (!servo.begin(baudrate, port_.c_str(), tx_gpio_, rx_gpio_)) {
        std::cerr << "Failed to open serial port\n";
        return false;
    }

    if (servo.Ping(id) < 0) {
        std::cerr << "Servo not responding\n";
        servo.end();
        return false;
    }

    if (!servo.FeedBack(id)) {
        std::cerr << "Failed to read servo feedback\n";
        servo.end();
        return false;
    }

    std::cout << "\n--- SMS_STS INFO ---\n";
    std::cout << "ID:          " << id << '\n';
    std::cout << "Baudrate:    " << baudrate << '\n';
    std::cout << "Status:      " << static_cast<int>(servo.Error) << '\n';

    std::cout << "\n--- FEEDBACK ---\n";
    std::cout << "Position:    " << servo.ReadPos(-1) << '\n';
    std::cout << "Speed:       " << servo.ReadSpeed(-1) << '\n';
    std::cout << "Load:        " << servo.ReadLoad(-1) << '\n';
    std::cout << "Voltage:     " << servo.ReadVoltage(-1) / 10.0 << " V\n";
    std::cout << "Temperature: " << servo.ReadTemper(-1) << " C\n";
    std::cout << "Moving:      " << servo.ReadMove(-1) << '\n';
    std::cout << "Current:     " << servo.ReadCurrent(-1) << " (raw)\n";

    std::cout << "\n--- CONFIGURATION ---\n";
    std::cout << "Mode:         " << servo.readByte(id, SMS_STS_MODE) << '\n';
    std::cout << "Torque enable:" << servo.readByte(id, SMS_STS_TORQUE_ENABLE) << '\n';
    std::cout << "EEPROM lock:  " << servo.readByte(id, SMS_STS_LOCK) << '\n';
    std::cout << "Acceleration: " << servo.ReadAcc(id) << '\n';
    std::cout << "Goal position: " << servo.readWord(id, SMS_STS_GOAL_POSITION_L) << '\n';
    std::cout << "Goal speed:    " << servo.readWord(id, SMS_STS_GOAL_SPEED_L) << '\n';
    std::cout << "Goal time:     " << servo.readWord(id, SMS_STS_GOAL_TIME_L) << '\n';
    std::cout << "Torque limit:  " << servo.readWord(id, SMS_STS_TORQUE_LIMIT_L) << '\n';

    servo.end();

    return true;
}
