// info@stce.rwth-aachen.de
#pragma once
#include "../../src/derivativeObjective.hpp"
#include <cassert>
#include <cmath>

template<typename T> 
void der_objective_t::f(const la::vector_t<SType<T>> &x, SOutType &y, const la::vector_t<T> &p) { 
  using namespace std;
  int n=x.size(); assert(n>1); assert(p.size()==n);
  SOutType y=0;
  for (int i=0;i<n;++i) y+=pow(p(i)*(sin(p(i))+x(i)),2);
}
