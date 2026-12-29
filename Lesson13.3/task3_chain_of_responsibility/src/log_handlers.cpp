#include "log_handlers.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <utility>

void LogHandler::setNext(LogHandler* next) {
    next_ = next;
}

void LogHandler::handle(const LogMessage& message) const {
    if (canHandle(message)) {
        process(message);
        return;
    }
    if (next_ != nullptr) {
        next_->handle(message);
        return;
    }
    throw std::runtime_error("Unhandled log message: " + message.message());
}

bool FatalErrorHandler::canHandle(const LogMessage& message) const {
    return message.type() == Type::FatalError;
}

void FatalErrorHandler::process(const LogMessage& message) const {
    throw std::runtime_error(message.message());
}

ErrorHandler::ErrorHandler(std::string path) : path_(std::move(path)) {}

bool ErrorHandler::canHandle(const LogMessage& message) const {
    return message.type() == Type::Error;
}

void ErrorHandler::process(const LogMessage& message) const {
    std::ofstream file(path_, std::ios::app);
    if (!file) {
        throw std::runtime_error("Cannot open file: " + path_);
    }
    file << "[error] " << message.message() << '\n';
}

bool WarningHandler::canHandle(const LogMessage& message) const {
    return message.type() == Type::Warning;
}

void WarningHandler::process(const LogMessage& message) const {
    std::cout << "[warning] " << message.message() << std::endl;
}

bool UnknownHandler::canHandle(const LogMessage& message) const {
    return message.type() == Type::Unknown;
}

void UnknownHandler::process(const LogMessage& message) const {
    throw std::runtime_error("Unhandled log message: " + message.message());
}
