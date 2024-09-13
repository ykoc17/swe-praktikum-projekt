#pragma once
#include "src/derivativeObjective.hpp"
#include <cassert>
#include <cmath>

template<typename T> 
void der_objective_t<T>::f(la::vector_t<SType<T>> &x, SOutType &y, const la::vector_t<T> &p) { 
    y = p(0)*x(0)*x(0); 
}