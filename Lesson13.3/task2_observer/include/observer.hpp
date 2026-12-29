#pragma once

#include <string>
#include <vector>

class Observable;

class Observer {
public:
    Observer() = default;
    Observer(const Observer&) = delete;
    Observer& operator=(const Observer&) = delete;
    virtual ~Observer();
    virtual void onWarning(const std::string& message) {}
    virtual void onError(const std::string& message) {}
    virtual void onFatalError(const std::string& message) {}

private:
    friend class Observable;
    std::vector<Observable*> subjects_;
};

class Observable {
public:
    Observable() = default;
    Observable(const Observable&) = delete;
    Observable& operator=(const Observable&) = delete;
    ~Observable();

    void addObserver(Observer* observer);
    void removeObserver(Observer* observer);

    void warning(const std::string& message) const;
    void error(const std::string& message) const;
    void fatalError(const std::string& message) const;

private:
    friend class Observer;
    std::vector<Observer*> observers_;
};
