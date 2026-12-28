#pragma once

#include "servo_control.hpp"

class UserInterface {
public:
    explicit UserInterface(ServoControl& servo_control);

    void run();

private:
    void scan();
    void print_help() const;

    ServoControl& servo_control_;
};
