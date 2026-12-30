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


#include "SMS_STS.h"
#include <iostream>
#include <iomanip>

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

    bool success = true;

    auto read_register = [&](const char* name, int address, int size = 1) {
        int value = (size == 1)
            ? servo.readByte(id, address)
            : servo.readWord(id, address);

        std::cout << std::right << std::setw(3) << address << " | "
                  << std::left << std::setw(35) << name << " | ";

        if (value == -1) {
            std::cout << "READ ERROR\n";
            success = false;
        } else {
            std::cout << value << '\n';
        }
    };

    std::cout << "\n--- EEPROM (READ ONLY) ---\n";

    read_register("Firmware version", SMS_STS_FIRMWARE_VER_L, 2);
    read_register("Model", SMS_STS_MODEL_L, 2);

    std::cout << "\n--- EEPROM (READ/WRITE) ---\n";

    read_register("ID", SMS_STS_ID);
    read_register("Baudrate", SMS_STS_BAUD_RATE);
    read_register("Return delay", SMS_STS_RETURN_DELAY);
    read_register("Response status level", SMS_STS_RESPONSE_STATUS_LEVEL);
    read_register("Min angle limit", SMS_STS_MIN_ANGLE_LIMIT_L, 2);
    read_register("Max angle limit", SMS_STS_MAX_ANGLE_LIMIT_L, 2);
    read_register("Max temperature limit", SMS_STS_MAX_TEMPERATURE_LIMIT);
    read_register("Max input voltage", SMS_STS_MAX_INPUT_VOLT);
    read_register("Min input voltage", SMS_STS_MIN_INPUT_VOLT);
    read_register("Max torque", SMS_STS_MAX_TORQUE_L, 2);
    read_register("Phase", SMS_STS_PHASE);
    read_register("Unloading condition", SMS_STS_UNLOADING_CONDITION);
    read_register("LED alarm condition", SMS_STS_LED_ALARM_CONDITION);
    read_register("Mode 0 P coefficient", SMS_STS_MODE0_P_COEF);
    read_register("Mode 0 D coefficient", SMS_STS_MODE0_D_COEF);
    read_register("Mode 0 I coefficient", SMS_STS_MODE0_I_COEF);
    read_register("Minimum startup force", SMS_STS_MINIMUM_STARTUP_FORCE_L, 2);
    read_register("CW dead zone", SMS_STS_CW_DEAD);
    read_register("CCW dead zone", SMS_STS_CCW_DEAD);
    read_register("Protection current", SMS_STS_PROTECTION_CURRENT_L, 2);
    read_register("Angular resolution", SMS_STS_ANGULAR_RESOLUTION);
    read_register("Offset", SMS_STS_OFS_L, 2);
    read_register("Operating mode", SMS_STS_MODE);
    read_register("Protective torque", SMS_STS_PROTECTIVE_TORQUE);
    read_register("Protection time", SMS_STS_PROTECTION_TIME);
    read_register("Overload torque", SMS_STS_OVERLOAD_TORQUE);
    read_register("Mode 1 P coefficient", SMS_STS_MODE1_P_COEF);
    read_register("Overcurrent protection time", SMS_STS_OVER_CURRENT_PROTECTION_TIME);
    read_register("Mode 1 I coefficient", SMS_STS_MODE1_I_COEF);

    std::cout << "\n--- SRAM (READ/WRITE) ---\n";

    read_register("Torque enable", SMS_STS_TORQUE_ENABLE);
    read_register("Acceleration", SMS_STS_ACC);
    read_register("Goal position", SMS_STS_GOAL_POSITION_L, 2);
    read_register("Goal time", SMS_STS_GOAL_TIME_L, 2);
    read_register("Goal speed", SMS_STS_GOAL_SPEED_L, 2);
    read_register("Torque limit", SMS_STS_TORQUE_LIMIT_L, 2);
    read_register("EEPROM lock", SMS_STS_LOCK);

    std::cout << "\n--- SRAM (READ ONLY) ---\n";

    read_register("Present position", SMS_STS_PRESENT_POSITION_L, 2);
    read_register("Present speed", SMS_STS_PRESENT_SPEED_L, 2);
    read_register("Present load", SMS_STS_PRESENT_LOAD_L, 2);
    read_register("Present voltage", SMS_STS_PRESENT_VOLTAGE);
    read_register("Present temperature", SMS_STS_PRESENT_TEMPERATURE);
    read_register("Moving", SMS_STS_MOVING);
    read_register("Present current", SMS_STS_PRESENT_CURRENT_L, 2);

    std::cout << "\n--- EXTENDED REGISTERS ---\n";

    read_register("Moving threshold", SMS_STS_MOVING_THRESHOLD);
    read_register("DTS", SMS_STS_DTS);
    read_register("Vk(ms)", SMS_STS_VK_MS);
    read_register("VMin", SMS_STS_VMIN);
    read_register("VMax", SMS_STS_VMAX);
    read_register("AMax", SMS_STS_AMAX);
    read_register("KAcc", SMS_STS_KACC);

    servo.end();

    return success;
}
