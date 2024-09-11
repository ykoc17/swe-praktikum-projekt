#pragma once
#include "../../src/derivativeObjective.hpp"
#include <cassert>
#include <cmath>

template<typename T> 
void der_objective_t::f(const la::vector_t<SType<T>> &x, SOutType &y, const la::vector_t<T> &p) { 
  IF( x[0] < 0)
  {
    y = -1*x[0]; 
  } ELSE(){

    y = 1*x[0];
  }
}