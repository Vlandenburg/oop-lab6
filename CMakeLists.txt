cmake_minimum_required(VERSION 3.14) # Подняли минимальную версию
project(oop_lab6_tests)

set(CMAKE_CXX_STANDARD 17)

# --- Подключение Google Test ---
include(FetchContent)
FetchContent_Declare(
  googletest
  # Используем более новую версию (1.14.0) вместо 1.11.0
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
  # Исправляем Warning (dev) CMP0135
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

# Для Windows: предотвращаем переопределение настроек компилятора родительского проекта
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# --- Основная программа ---
add_executable(lab6 main.cpp)

# --- Тесты ---
enable_testing()

add_executable(runTests tests.cpp)
target_link_libraries(runTests gtest gtest_main)

# Команда для автозапуска
add_test(NAME GoogleTests COMMAND runTests)