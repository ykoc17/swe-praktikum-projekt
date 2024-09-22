#pragma once
#include "src/derivativeObjective.hpp"
#include "src/derivativeFreeObjective.hpp"
#include <cassert>
#include <cmath>

template<typename T> 
void der_objective_t<T>::f(la::vector_t<SType<T>> &x, SOutType &y, const la::vector_t<T> &p) { 
  using namespace std;
  y = 20 + x(0)*x(0) + x(1)*x(1) - 10 * (cos(2*M_PI*x(0)) + cos(2*M_PI*x(1)));
}

template<typename T>
T der_free_objective_t::function(const la::vector_t<T>& x, const la::vector_t<T>& p) { 
  T y = 20 + x(0)*x(0) + x(1)*x(1) - 10 * (cos(2*M_PI*x(0)) + cos(2*M_PI*x(1)));
  return y;
}