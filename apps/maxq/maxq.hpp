#pragma once
#include "src/derivativeObjective.hpp"
#include "src/derivativeFreeObjective.hpp"
#include <cassert>
#include <cmath>

int max_dim = 13;

template<typename T> 
void der_objective_t<T>::f(la::vector_t<SType<T>> &x, SOutType &y, const la::vector_t<T> &p) { 
    y = x[0] * x[0];
    for (int i = 1; i < max_dim; ++i) {
        IF (x[i] * x[i] > SType<double>(value(y))) {
            y = x[i] * x[i];
        }
    }
}

template<typename T>
T der_free_objective_t::function(const la::vector_t<T>& x, const la::vector_t<T>& p) { 
    T y = x[0] * x[0];
    for (int i = 1; i < max_dim; ++i) {
        if (x[i] * x[i] > y) {
            y = x[i] * x[i];
        }
    }
  return y;
}