#include "log_observers.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <utility>

namespace {

void appendToFile(const std::string& path, const std::string& line) {
    std::ofstream file(path, std::ios::app);
    if (!file) {
        throw std::runtime_error("Cannot open file: " + path);
    }
    file << line << '\n';
}

}

void WarningConsoleObserver::onWarning(const std::string& message) {
    std::cout << "[warning] " << message << std::endl;
}

ErrorFileObserver::ErrorFileObserver(std::string path) : path_(std::move(path)) {}

void ErrorFileObserver::onError(const std::string& message) {
    appendToFile(path_, "[error] " + message);
}

FatalErrorObserver::FatalErrorObserver(std::string path) : path_(std::move(path)) {}

void FatalErrorObserver::onFatalError(const std::string& message) {
    std::cout << "[fatal] " << message << std::endl;
    appendToFile(path_, "[fatal] " + message);
}
