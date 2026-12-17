# подключение модуля для работы с зависимостями
include(FetchContent)

# настройки сборки googletest из исходников
set(BUILD_GMOCK OFF)
set(INSTALL_GTEST OFF)
set(gtest_force_shared_crt ON)

# поиск установленного googletest с загрузкой исходников при необходимости
FetchContent_Declare(GTest
    URL https://codeload.github.com/google/googletest/tar.gz/refs/tags/v1.17.0
    FIND_PACKAGE_ARGS CONFIG
)
FetchContent_MakeAvailable(GTest)

# сборка программы с тестами и подключение библиотек
add_executable(matrix_tests matrix_tests.cpp)
target_link_libraries(matrix_tests PRIVATE matrix GTest::gtest_main)

# обнаружение тестов и регистрация в ctest
include(GoogleTest)
gtest_discover_tests(matrix_tests)
