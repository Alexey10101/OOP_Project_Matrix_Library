# исходники статической библиотеки
add_library(
    matrix STATIC
    MatrixLibrary.cpp
    Matrix/Matrix.cpp
    LinearSolver/LinearSolver.cpp
)

# заголовки и стандарт c++ для подключающих библиотеку целей
target_include_directories(matrix PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_features(matrix PUBLIC cxx_std_17)
