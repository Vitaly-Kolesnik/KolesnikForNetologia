#pragma once

#include <string>

#include "observer.hpp"

class WarningConsoleObserver : public Observer {
public:
    void onWarning(const std::string& message) override;
};

class ErrorFileObserver : public Observer {
public:
    explicit ErrorFileObserver(std::string path);
    void onError(const std::string& message) override;

private:
    std::string path_;
};

class FatalErrorObserver : public Observer {
public:
    explicit FatalErrorObserver(std::string path);
    void onFatalError(const std::string& message) override;

private:
    std::string path_;
};
