#pragma once
#include "src/derivativeObjective.hpp"
#include "src/derivativeFreeObjective.hpp"
#include <cassert>
#include <cmath>

template<typename T> 
void der_objective_t<T>::f(la::vector_t<SType<T>> &x, SOutType &y, const la::vector_t<T> &p) { 
  IF( 5*x[0] + x[1] > -5*x[0] + x[1])
  {
    IF(5*x[0] + x[1] > x[0]*x[0] + x[1]*x[1] + 4*x[1]) {
      y = 5*x[0] + x[1];

    } ELSE(){
      y = x[0]*x[0] + x[1]*x[1] + 4*x[1];

    } 
  } ELSE(){

    IF(-5*x[0] + x[1] > x[0]*x[0] + x[1]*x[1] + 4*x[1]) {
      y = -5*x[0] + x[1];

    } ELSE(){
      y = x[0]*x[0] + x[1]*x[1] + 4*x[1];
    }
  }
}

template<typename T>
T der_free_objective_t::function(const la::vector_t<T>& x, const la::vector_t<T>& p) { 
  T y;
  if (5*x(0) + x(1) > -5*x(0) + x(1)) {
    if (5*x(0) + x(1) > x(0)*x(0) + x(1)*x(1) + 4*x(1)) {
      y = 5*x(0) + x(1);
    } else {
      y = x(0)*x(0) + x(1)*x(1) + 4*x(1);
    }
  } else {
    if (-5*x(0) + x(1) > x(0)*x(0) + x(1)*x(1) + 4*x(1)) {
      y = -5*x(0) + x(1);
    } else {
      y = x(0)*x(0) + x(1)*x(1) + 4*x(1);
    }
  }
  return y;
}