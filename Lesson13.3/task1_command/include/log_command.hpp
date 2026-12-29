#pragma once

#include <string>

class LogCommand {
public:
    explicit LogCommand(std::string message);
    virtual ~LogCommand() = default;
    virtual void print(const std::string& message) = 0;

    const std::string& message() const noexcept;

private:
    std::string message_;
};

class ConsoleLogCommand : public LogCommand {
public:
    explicit ConsoleLogCommand(std::string message);
    void print(const std::string& message) override;
};

class FileLogCommand : public LogCommand {
public:
    FileLogCommand(std::string message, std::string path);
    void print(const std::string& message) override;

private:
    std::string path_;
};

void print(LogCommand& command);
