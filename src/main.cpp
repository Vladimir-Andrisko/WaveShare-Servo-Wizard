#include "servo_control.hpp"
#include "user_interface.hpp"

#include <charconv>
#include <iostream>
#include <string_view>

int main(int argc, char* argv[])
{
    auto usage = [&]() {
        std::cerr << "Usage: " << argv[0]
                  << " <serial_port> <tx_enable_gpio> <rx_enable_gpio>\n";
    };

    if (argc != 4) {
        usage();
        return 1;
    }

    auto parse_gpio = [](std::string_view text, unsigned int& gpio) {
        const auto* end = text.data() + text.size();
        const auto result = std::from_chars(text.data(), end, gpio);
        return result.ec == std::errc{} && result.ptr == end;
    };

    unsigned int tx_gpio = 0;
    unsigned int rx_gpio = 0;

    if (!parse_gpio(argv[2], tx_gpio) ||
        !parse_gpio(argv[3], rx_gpio)) {
        usage();
        return 1;
    }

    ServoControl servo_control(argv[1], tx_gpio, rx_gpio);
    UserInterface user_interface(servo_control);
    user_interface.run();
}
