# минимальная версия cmake и имя проекта
cmake_minimum_required(VERSION 3.24)
project(MatrixCoursework LANGUAGES CXX)

# общие настройки компиляции и описание команд для редактора
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# кодировка исходников при сборке компилятором msvc
add_compile_options("$<$<COMPILE_LANG_AND_ID:CXX,MSVC>:/utf-8>")

# подключение библиотеки
add_subdirectory(Library)

# сборка и регистрация тестов по опции
option(BUILD_TESTING "Build matrix library tests" ON)
if (BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()
