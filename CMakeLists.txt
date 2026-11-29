
cmake_minimum_required(VERSION 3.16)

project(Advanced_Fault_Tolerant_Controller
       VERSION 1.0
       LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

include_directories(include)

enable_testing()

# Main controller
add_executable(controller
    src/main.c
    src/controller.c
    src/watchdog.c
    src/fault_injection.c
    src/task_scheduler.c
    src/fault_logger.c
)

# Controller unit tests
add_executable(test_controller
    tests/test_controller.c
    src/controller.c
    src/watchdog.c
    src/fault_injection.c
    src/task_scheduler.c
    src/fault_logger.c
)

add_test(NAME ControllerTests COMMAND test_controller)

# Watchdog unit tests
add_executable(test_watchdog
    tests/test_watchdog.c
    src/watchdog.c
    src/controller.c
    src/fault_logger.c
)

add_test(NAME WatchdogTests COMMAND test_watchdog)

# Standalone scheduler demonstration
add_executable(scheduler_demo
    src/scheduler_demo.c
    src/task_scheduler.c
)

# Scheduler unit tests
add_executable(test_scheduler
    tests/test_scheduler.c
    src/task_scheduler.c
)

add_test(NAME SchedulerTests COMMAND test_scheduler)

# Integrated controller and scheduler demonstration
add_executable(controller_scheduler_demo
    src/controller_scheduler_demo.c
    src/controller.c
    src/watchdog.c
    src/task_scheduler.c
    src/fault_logger.c
)

# Redundant controller demonstration
add_executable(redundancy_demo
    src/redundancy_demo.c
    src/controller.c
    src/watchdog.c
    src/redundant_controller.c
    src/fault_logger.c
)

# Redundant controller unit tests
add_executable(test_redundant_controller
    tests/test_redundant_controller.c
    src/redundant_controller.c
    src/fault_logger.c
)

add_test(
    NAME RedundantControllerTests
    COMMAND test_redundant_controller
)

# Complete fault-tolerant system integration
add_executable(fault_tolerant_system_demo
    src/fault_tolerant_system_demo.c
    src/controller.c
    src/watchdog.c
    src/task_scheduler.c
    src/redundant_controller.c
    src/fault_logger.c
    src/telemetry.c
    src/i2c.c
)

# UART communication demonstration
add_executable(uart_demo
    src/uart_demo.c
    src/uart.c
    src/fault_logger.c
)

# UART unit tests
add_executable(test_uart
    tests/test_uart.c
    src/uart.c
    src/fault_logger.c
)

add_test(NAME UARTTests COMMAND test_uart)

# SPI communication demonstration
add_executable(spi_demo
    src/spi_demo.c
    src/spi.c
    src/fault_logger.c
)

# SPI unit tests
add_executable(test_spi
    tests/test_spi.c
    src/spi.c
    src/fault_logger.c
)

add_test(NAME SPITests COMMAND test_spi)

# I2C communication demonstration
add_executable(i2c_demo
    src/i2c_demo.c
    src/i2c.c
    src/fault_logger.c
)

# I2C unit tests
add_executable(test_i2c
    tests/test_i2c.c
    src/i2c.c
    src/fault_logger.c
)

add_test(NAME I2CTests COMMAND test_i2c)

# Fault logger demonstration
add_executable(fault_logger_demo
    src/fault_logger_demo.c
    src/fault_logger.c
)

# Fault logger unit tests
add_executable(test_fault_logger
    tests/test_fault_logger.c
    src/fault_logger.c
)

add_test(NAME FaultLoggerTests COMMAND test_fault_logger)

# Telemetry demonstration
add_executable(telemetry_demo
    src/telemetry_demo.c
    src/telemetry.c
)

# Telemetry unit tests
add_executable(test_telemetry
    tests/test_telemetry.c
    src/telemetry.c
)

add_test(NAME TelemetryTests COMMAND test_telemetry)
