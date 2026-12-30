#pragma once

#include <array>
#include <functional>
#include <string>
#include <vector>

class ServoControl {
public:
    struct ServoInfo {
        int id;
        int baudrate;
    };

    using BaudrateCallback = std::function<void(int baudrate, bool opened)>;
    using ServoCallback = std::function<void(const ServoInfo&)>;

    ServoControl(std::string port, unsigned int tx_gpio, unsigned int rx_gpio);
    bool read_states(int id, int baudrate);

    std::vector<ServoInfo> scan(
        const BaudrateCallback& on_baudrate = {},
        const ServoCallback& on_servo = {});

private:
    static constexpr std::array<int, 8> BAUDRATES = {
        1000000, 500000, 250000, 128000,
        115200, 76800, 57600, 38400
    };

    std::string port_;
    unsigned int tx_gpio_;
    unsigned int rx_gpio_;
};
