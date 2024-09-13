#pragma once
#include "src/derivativeObjective.hpp"
#include "src/derivativeFreeObjective.hpp"
#include <cassert>
#include <cmath>

template<typename T> 
void der_objective_t<T>::f(la::vector_t<SType<T>> &x, SOutType &y, const la::vector_t<T> &p) { 
  IF( x[0] < 0)
  {
    y = -1*x[0]; 
  } ELSE(){

    y = 1*x[0];
  }
}

template<typename T>
T der_free_objective_t::function(const la::vector_t<T>& x, const la::vector_t<T>& p) { 
  T y;
  if (x(0) < 0) {
    y = -1*x(0);
  } else {
    y = 1*x(0);
  }
  return y;
}