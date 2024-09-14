#pragma once
#include "src/derivativeObjective.hpp"
#include "src/derivativeFreeObjective.hpp"
#include <cassert>
#include <cmath>

template<typename T> 
void der_objective_t<T>::f(la::vector_t<SType<T>> &x, SOutType &y, const la::vector_t<T> &p) { 
    y = p(0)*x(0)*x(0) + p(1)*x(1)*x(1) + p(2)*x(0)*x(1) + p(3)*x(0) + p(4)*x(1) + p(5); 
}

template<typename T> 
T der_free_objective_t::function(const la::vector_t<T>& x, const la::vector_t<T>& p) { 
  T y = p(0)*x(0)*x(0) + p(1)*x(1)*x(1) + p(2)*x(0)*x(1) + p(3)*x(0) + p(4)*x(1) + p(5); 
  return y;
}