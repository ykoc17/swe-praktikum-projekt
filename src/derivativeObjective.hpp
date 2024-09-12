#pragma once

#include "linearAlgebra.hpp"
#include "SType.hpp"
#include <iostream>


template<typename T>
struct der_objective_t {
  static void f(const la::vector_t<SType<T>> &x, SOutType &y, const la::vector_t<T> &p);
  static std::tuple<T, T, la::vector_t<T>> function_and_derivative(const la::vector_t<T>& x_in, const la::vector_t<T>& p_in, double smfactor=std::numeric_limits<double>::max());
};

template<typename T>
std::tuple<T, T, la::vector_t<T>> der_objective_t<T>::function_and_derivative(const la::vector_t<T>& x_in, const la::vector_t<T>& p_in, double smfactor) {
  auto tape_ptr = tape::make_smart_tape_ptr();
  la::vector_t<SType<T>> x(x_in.size());
  for (int i = 0; i < x_in.size(); i++) {
    value(x[i]) = x_in[i];
  }
  set_smfactor(smfactor);

  SOutType y;
  
  SMOOTHING() {

		f(x, y, p_in);

	} SMOOTHING_END()

	y.seed(1.);

  std::cout << "x[0] = " << value(x[0]) << std::endl;
  std::cout << "x[1] = " << value(x[1]) << std::endl;

  std::cout << "backprop begin" << std::endl;
	BACKPROP_BEGIN();
    auto disc_val = value(y);
  BACKPROP_END();
    auto smooth_val = value(y);
  std::cout << "backprop end" << std::endl;

  std::cout << "x[0] = " << value(x[0]) << std::endl;
  std::cout << "x[1] = " << value(x[1]) << std::endl;
  std::cout << "dy/dx0 = " << derivative(x[0]) << std::endl;
  std::cout << "dy/dx1 = " << derivative(x[1]) << std::endl;

	// Smooth derivative
  la::vector_t<T> dydx(x.size());
  for (int i = 0; i < x.size(); i++) {
    dydx[i] = derivative(x[i]);
  }

  return std::make_tuple(disc_val, smooth_val, dydx);
}
