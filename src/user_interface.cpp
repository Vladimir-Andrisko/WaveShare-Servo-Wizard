#include "user_interface.hpp"

#include <exception>
#include <iostream>
#include <string>

UserInterface::UserInterface(ServoControl& servo_control)
    : servo_control_(servo_control) {}

void UserInterface::run()
{
    print_help();

    std::string command;
    while (std::cout << "> " << std::flush,
           std::getline(std::cin, command)) {
        if (command == "scan") {
            try {
                scan();
            } catch (const std::exception& e) {
                std::cerr << "Scan failed: " << e.what() << '\n';
            }
        } else if (command == "help") {
            print_help();
        } else if (command == "exit" || command == "quit") {
            break;
        } else if (!command.empty()) {
            std::cout << "Unknown command. Type help.\n";
        }
    }
}

void UserInterface::scan()
{
    int skipped = 0;

    const auto servos = servo_control_.scan(
        [&skipped](int baudrate, bool opened) {
            if (opened) {
                std::cout << "Scanning baudrate " << baudrate << " ...\n"
                          << std::flush;
            } else {
                ++skipped;
                std::cerr << "Could not open port at " << baudrate
                          << " baud. Skipping.\n";
            }
        },
        [](const ServoControl::ServoInfo& servo) {
            std::cout << "  Found servo: ID " << servo.id
                      << ", baudrate " << servo.baudrate << '\n'
                      << std::flush;
        });

    std::cout << "Scan finished. Found " << servos.size() << " servo(s).\n";
    if (skipped != 0) {
        std::cout << "Warning: " << skipped << " of 8 baudrates were skipped.\n";
    }
}

void UserInterface::print_help() const
{
    std::cout << "Commands:\n"
              << "  scan  - scan all IDs and baudrates\n"
              << "  help  - show commands\n"
              << "  exit  - close program\n";
}
