#pragma once

#include "linearAlgebra.hpp"
#include "SType.hpp"
#include <iostream>


template<typename T>
class der_objective_t {
  static void f(SType<T> &x, SOutType &y, const la::vector_t<T> &p);
  static std::tuple<T, T, T> func_and_der(const la::vector_t<T>& x_in, const la::vector_t<T>& p_in, double smfactor);
};

template<typename T>
std::tuple<T, T, T> der_objective_t<T>::func_and_der(const la::vector_t<T>& x_in, const la::vector_t<T>& p_in, double smfactor=std::numeric_limits<double>::max()) {
  auto tape_ptr = tape::make_smart_tape_ptr();
  SType<T> x = x_in[0];
  set_smfactor(smfactor);
  SOutType y;
  SMOOTHING() {

		f(x, y, p_in);

	} SMOOTHING_END()

	y.seed(1.);

	BACKPROP_BEGIN();
    auto disc_val = value(y);
  BACKPROP_END();
    auto smooth_val = value(y);

	// Smooth derivative
	double dydx = derivative(x);

  return std::make_tuple(disc_val, smooth_val, dydx);
}
