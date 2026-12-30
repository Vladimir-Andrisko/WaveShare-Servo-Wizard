#include "servo_control.hpp"
#include "user_interface.hpp"
#include "SMS_STS.h"

#include <charconv>
#include <iostream>
#include <string_view>

#include <string>

int main(int argc, char* argv[])
{
    if (argc != 6) {
        std::cerr << "Usage: " << argv[0] << " <port> <tx_gpio> <rx_gpio> <id> <baudrate>\n";
        return 1;
    }

    ServoControl servo(argv[1], std::stoul(argv[2]), std::stoul(argv[3]));

    return servo.read_states(std::stoi(argv[4]), std::stoi(argv[5])) ? 0 : 1;
}
