#pragma once
#include "src/derivativeObjective.hpp"
#include "src/derivativeFreeObjective.hpp"
#include <cassert>
#include <cmath>

template<typename T> 
void der_objective_t<T>::f(la::vector_t<SType<T>> &x, SOutType &y, const la::vector_t<T> &p) { 
  IF(x(0) < SType<double>(4)) {
      y = -x(0);
  } 
  IF(x(0) < SType<double>(10) && x(0) >= SType<double>(4)) {
      y = -0.3*x(0)-5.0;
  }
  IF(x(0) >= SType<double>(10)) {
      y = (x(0)-12.0)*(x(0)-12.0)-10.0;
  }
}

template<typename T>
T der_free_objective_t::function(const la::vector_t<T>& x, const la::vector_t<T>& p) { 
  T y;
  if (x(0) < 4.0) {
      y = -x(0);
  } 
  if (x(0) < 10.0 && x(0) >= 4) {
      y = -0.3*x(0)-5.0;
  }
  if (x(0) >= 10.0) {
      y = (x(0)-12.0)*(x(0)-12.0)-10.0;
  }
  return y;
}