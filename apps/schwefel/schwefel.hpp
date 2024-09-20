#pragma once
#include "src/derivativeObjective.hpp"
#include "src/derivativeFreeObjective.hpp"
#include <cassert>
#include <cmath>

template<typename T> 
void der_objective_t<T>::f(la::vector_t<SType<T>> &x, SOutType &y, const la::vector_t<T> &p) { 
  using namespace std;
  IF (x(0)>=0) {
    IF (x(1)>=0) {
      y = 418.9829 * 2 - x(0) * sin(pow(x(0),0.5)) - x(1) * sin(pow(x(1),0.5));
    } ELSE () {
      y = 418.9829 * 2 - x(0) * sin(pow(x(0),0.5)) - x(1) * sin(pow(-1*x(1),0.5));
    }
  } ELSE () {
    IF (x(1)>=0) {
      y = 418.9829 * 2 - x(0) * sin(pow(-1*x(0),0.5)) - x(1) * sin(pow(x(1),0.5));
    } ELSE () {
      y = 418.9829 * 2 - x(0) * sin(pow(-1*x(0),0.5)) - x(1) * sin(pow(-1*x(1),0.5));
    }
  }
}

template<typename T>
T der_free_objective_t::function(const la::vector_t<T>& x, const la::vector_t<T>& p) { 
  int d = x.size();
  double sum = 0;
  for (int i=0; i<d; i++) {
    sum += x[i] * sin(sqrt(abs(x[i])));
  }
  T y = 418.9829 * d - sum;
  return y;
}