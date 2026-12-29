#include "log_command.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <utility>

LogCommand::LogCommand(std::string message) : message_(std::move(message)) {}

const std::string& LogCommand::message() const noexcept {
    return message_;
}

ConsoleLogCommand::ConsoleLogCommand(std::string message) : LogCommand(std::move(message)) {}

void ConsoleLogCommand::print(const std::string& message) {
    std::cout << message << std::endl;
}

FileLogCommand::FileLogCommand(std::string message, std::string path)
    : LogCommand(std::move(message)), path_(std::move(path)) {}

void FileLogCommand::print(const std::string& message) {
    std::ofstream file(path_, std::ios::app);
    if (!file) {
        throw std::runtime_error("Cannot open file: " + path_);
    }
    file << message << '\n';
}

void print(LogCommand& command) {
    command.print(command.message());
}
