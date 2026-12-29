add_executable(task2_observer
    main.cpp
    src/observer.cpp
    src/log_observers.cpp
)

target_include_directories(task2_observer PRIVATE include)
