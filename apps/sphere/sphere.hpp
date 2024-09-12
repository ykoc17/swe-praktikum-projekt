// info@stce.rwth-aachen.de
#pragma once

#include "src/derivativeFreeObjective.hpp"
#include "src/derivativeObjective.hpp"
#include <cassert>
#include <cmath>

template<typename T> 
T der_free_objective_t::function(const la::vector_t<T>& x, const la::vector_t<T>& p) { 
  using namespace std;
  int n=x.size(); assert(n>1); assert(p.size()==n);
  T y=0;
  for (int i=0;i<n;++i) y+=pow(p(i)*(sin(p(i))+x(i)),2);
  return y;
}

template<typename T> 
void der_objective_t<T>::f(const la::vector_t<SType<T>> &x, SOutType &y, const la::vector_t<T> &p) { 
  using namespace std;
  int n=x.size(); assert(n>1); assert(p.size()==n);
  y=((p(0)*(sin(p(0))+x(0)))*(p(0)*(sin(p(0))+x(0)))) + ((p(1)*(sin(p(1))+x(1)))*(p(1)*(sin(p(1))+x(1))));
}
