#include <iostream>
#include <stdexcept>
#include <vector>

#include "log_handlers.hpp"
#include "log_message.hpp"

int main() {
    FatalErrorHandler fatal_handler;
    ErrorHandler error_handler("task3_errors.log");
    WarningHandler warning_handler;
    UnknownHandler unknown_handler;

    fatal_handler.setNext(&error_handler);
    error_handler.setNext(&warning_handler);
    warning_handler.setNext(&unknown_handler);

    const std::vector<LogMessage> messages = {
        {Type::Warning, "disk space is running low"},
        {Type::Error, "cannot open configuration file"},
        {Type::FatalError, "database is corrupted"},
        {Type::Unknown, "some unrecognized event"},
    };

    std::cout << "=== Chain: fatal -> error -> warning -> unknown ===" << std::endl;
    for (const LogMessage& message : messages) {
        try {
            fatal_handler.handle(message);
        } catch (const std::runtime_error& e) {
            std::cout << "Exception: " << e.what() << std::endl;
        }
    }
    std::cout << "Errors written to task3_errors.log" << std::endl;

    return 0;
}
