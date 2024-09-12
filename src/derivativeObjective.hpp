#pragma once

#include "linearAlgebra.hpp"
#include "SType.hpp"
#include <iostream>


template<typename T>
class der_objective_t {
  static void f(const la::vector_t<SType<T>> &x, SOutType &y, const la::vector_t<T> &p);
  static std::tuple<T, T, la::vector_t<T>> function_and_derivative(const la::vector_t<T>& x_in, const la::vector_t<T>& p_in, double smfactor);
};

template<typename T>
std::tuple<T, T, la::vector_t<T>> der_objective_t<T>::function_and_derivative(const la::vector_t<T>& x_in, const la::vector_t<T>& p_in, double smfactor=std::numeric_limits<double>::max()) {
  auto tape_ptr = tape::make_smart_tape_ptr();
  const la::vector_t<SType<T>> x;
  x.reserve(x_in.size());
  for (int i = 0; i < x_in.size(); i++) {
    x[i] = x_in[i];
  }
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
  la::vector_t<T> dydx(x.size());
  for (int i = 0; i < x.size(); i++) {
    dydx[i] = x[i].derivative();
  }

  return std::make_tuple(disc_val, smooth_val, dydx);
}
