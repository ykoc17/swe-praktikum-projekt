#pragma once

#include "derivativeMinimizer.hpp"
#include "linearAlgebra.hpp"
#include "derivativeObjective.hpp"
#include <thread>
#include <chrono>



template<typename T>
class gradientdescent_minimizer_t : public der_minimizer_t<T> {
    using der_minimizer_t<T>::_states;
    using der_minimizer_t<T>::_parameters;
    using der_minimizer_t<T>::_accuracy;
    using der_minimizer_t<T>::_trace;
    using der_minimizer_t<T>::_smfactor;
  public:
    gradientdescent_minimizer_t(const T& accuracy, bool trace=false, double smfactor=std::numeric_limits<double>::max());
    la::vector_t<T> run(la::vector_t<T>, const la::vector_t<T>&);
};


template<typename T>
gradientdescent_minimizer_t<T>::gradientdescent_minimizer_t(const T& accuracy, bool trace, double smfactor) : der_minimizer_t<T>(accuracy, trace, smfactor) {}

template<typename T>
la::vector_t<T> gradientdescent_minimizer_t<T>::run(la::vector_t<T> x, const la::vector_t<T>& p) {
  std::cout << "x_0= " << x(0) << std::endl;
  std::cout << "x_1= " << x(1) << std::endl;
  auto [y_disc, y, dydx] = der_objective_t<T>::function_and_derivative(x, p, _smfactor);
  std::cout << "y_0= " << y << std::endl;
  std::cout << "dydx0= " << dydx(0) << std::endl;
  std::cout << "dydx1= " << dydx(1) << std::endl;
  std::cout << "" << std::endl;

  //TODO: logic for y_disc, y? Now always y_smooth used
  T y_prev;
  if (_trace) { _states.push_back(x); _parameters=p; }
  do {
    y_prev=y;
    double alpha=2.;
    while (y_prev <= y && alpha > _accuracy) {
      la::vector_t<T> x_trial=x;
      alpha/=2.;
      std::cout << "alpha= " << alpha << std::endl;
      x_trial-=alpha*dydx;
      std::cout << "x_trial= " << x_trial(0) << std::endl;
      auto [y_disc_trial, y_trial, dydx_trial] = der_objective_t<T>::function_and_derivative(x_trial, p, _smfactor);
      y=y_trial;
      std::cout << "y_trial= " << y << std::endl;
    }
    std::cout << "alpha_end= " << alpha << std::endl;
    std::cout << "y= " << y << std::endl;
    std::cout << "dydx0= " << dydx(0) << std::endl;
    std::cout << "dydx1= " << dydx(1) << std::endl;
    std::cout << "x calculated " << std::endl;
    x-=alpha*dydx;
    std::cout << "x0= " << x(0) << std::endl;
    std::cout << "x1= " << x(1) << std::endl;
    if (_trace) _states.push_back(x);
    auto [y_disc_new, y_new, dydx_new] = der_objective_t<T>::function_and_derivative(x, p, _smfactor);
    dydx=dydx_new;
    std::cout << "y= " << y << std::endl;
    std::cout << "dydx0= " << dydx(0) << std::endl;
    std::cout << "dydx1= " << dydx(1) << std::endl;
    std::cout << "norm= " << dydx.norm() << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    std::cout << "" << std::endl;
  } while (dydx.norm()>_accuracy);
  return x;
}


