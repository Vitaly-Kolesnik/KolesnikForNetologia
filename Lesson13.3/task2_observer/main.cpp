#include <iostream>

#include "log_observers.hpp"
#include "observer.hpp"

int main() {
    Observable logger;

    WarningConsoleObserver warning_observer;
    ErrorFileObserver error_observer("task2_errors.log");
    FatalErrorObserver fatal_observer("task2_fatal.log");

    logger.addObserver(&warning_observer);
    logger.addObserver(&error_observer);
    logger.addObserver(&fatal_observer);

    std::cout << "=== Events with all observers attached ===" << std::endl;
    logger.warning("disk space is running low");
    logger.error("cannot open configuration file");
    logger.fatalError("database is corrupted");
    std::cout << "Errors written to task2_errors.log, fatal errors to task2_fatal.log" << std::endl;

    std::cout << "=== Observer destroyed while subject is alive ===" << std::endl;
    {
        ErrorFileObserver temporary_observer("task2_temp.log");
        logger.addObserver(&temporary_observer);
        logger.error("message while temporary observer is alive");
    }
    logger.error("message after temporary observer was destroyed");
    std::cout << "No dangling pointers: destroyed observer unregistered itself" << std::endl;

    std::cout << "=== Subject destroyed while observers are alive ===" << std::endl;
    {
        Observable short_lived;
        short_lived.addObserver(&warning_observer);
        short_lived.warning("message from short-lived subject");
    }
    logger.warning("observers still usable after another subject died");

    return 0;
}
