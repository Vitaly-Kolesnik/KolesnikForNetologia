add_executable(task3_chain_of_responsibility
    main.cpp
    src/log_message.cpp
    src/log_handlers.cpp
)

target_include_directories(task3_chain_of_responsibility PRIVATE include)
