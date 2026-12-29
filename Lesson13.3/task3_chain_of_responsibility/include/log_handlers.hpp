#pragma once

#include <string>

#include "log_message.hpp"

class LogHandler {
public:
    virtual ~LogHandler() = default;

    void setNext(LogHandler* next);
    void handle(const LogMessage& message) const;

private:
    virtual bool canHandle(const LogMessage& message) const = 0;
    virtual void process(const LogMessage& message) const = 0;

    LogHandler* next_ = nullptr;
};

class FatalErrorHandler : public LogHandler {
private:
    bool canHandle(const LogMessage& message) const override;
    void process(const LogMessage& message) const override;
};

class ErrorHandler : public LogHandler {
public:
    explicit ErrorHandler(std::string path);

private:
    bool canHandle(const LogMessage& message) const override;
    void process(const LogMessage& message) const override;

    std::string path_;
};

class WarningHandler : public LogHandler {
private:
    bool canHandle(const LogMessage& message) const override;
    void process(const LogMessage& message) const override;
};

class UnknownHandler : public LogHandler {
private:
    bool canHandle(const LogMessage& message) const override;
    void process(const LogMessage& message) const override;
};
