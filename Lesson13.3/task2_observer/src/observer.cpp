#include "observer.hpp"

#include <algorithm>

Observer::~Observer() {
    for (Observable* subject : subjects_) {
        auto& observers = subject->observers_;
        observers.erase(std::remove(observers.begin(), observers.end(), this), observers.end());
    }
}

Observable::~Observable() {
    for (Observer* observer : observers_) {
        auto& subjects = observer->subjects_;
        subjects.erase(std::remove(subjects.begin(), subjects.end(), this), subjects.end());
    }
}

void Observable::addObserver(Observer* observer) {
    if (observer == nullptr) {
        return;
    }
    if (std::find(observers_.begin(), observers_.end(), observer) != observers_.end()) {
        return;
    }
    observers_.push_back(observer);
    observer->subjects_.push_back(this);
}

void Observable::removeObserver(Observer* observer) {
    auto it = std::find(observers_.begin(), observers_.end(), observer);
    if (it == observers_.end()) {
        return;
    }
    observers_.erase(it);
    auto& subjects = observer->subjects_;
    subjects.erase(std::remove(subjects.begin(), subjects.end(), this), subjects.end());
}

void Observable::warning(const std::string& message) const {
    for (Observer* observer : observers_) {
        observer->onWarning(message);
    }
}

void Observable::error(const std::string& message) const {
    for (Observer* observer : observers_) {
        observer->onError(message);
    }
}

void Observable::fatalError(const std::string& message) const {
    for (Observer* observer : observers_) {
        observer->onFatalError(message);
    }
}
