#pragma once

#include "Matrix/Matrix.hpp"
#include "LinearSolver/LinearSolver.hpp"

#include <iosfwd>
#include <string>

void ShowSolution(const std::string& label, const ILinearSolver& solver,
                  const Matrix& coefficients, const Matrix& rightPart, std::ostream& output);
void RunDemo(std::ostream& output);
