#include <iostream>

#include "log_command.hpp"

int main() {
    const std::string log_path = "task1_log.txt";

    ConsoleLogCommand console_command("Hello from console command");
    FileLogCommand file_command("Hello from file command", log_path);

    std::cout << "=== Console command ===" << std::endl;
    print(console_command);

    std::cout << "=== File command ===" << std::endl;
    print(file_command);
    std::cout << "Message written to " << log_path << std::endl;

    std::cout << "=== Polymorphic execution ===" << std::endl;
    LogCommand* commands[] = {
        &console_command,
        &file_command,
    };
    for (LogCommand* command : commands) {
        print(*command);
    }

    return 0;
}
