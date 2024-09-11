// info@stce.rwth-aachen.de
#pragma once
#include "../../src/derivativeObjective.hpp"
#include <cassert>
#include <cmath>

/* template<typename T> 
T der_objective_t::f(const la::vector_t<T> &x, const la::vector_t<T> &p) { 
  using namespace std;
  int n=x.size(); assert(n>1); assert(p.size()==n);
  T y=0;
  for (int i=0;i<n;++i) y+=pow(p(i)*(sin(p(i))+x(i)),2);
  return y;
} */

template<typename T> 
void der_objective_t::f(SType<T> &x, SOutType &y, const la::vector_t<T> &p) { 
  IF( x < 0)
  {
    y = -1*x; 
  } ELSE(){

    y = 1*x;
  }
}
