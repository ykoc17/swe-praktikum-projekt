#pragma once

#include "derivativeMinimizer.hpp"
#include "linearAlgebra.hpp"
#include "derivativeObjective.hpp"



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
  auto [y_disc, y, dydx] = der_objective_t<T>::function_and_derivative(x, p, _smfactor);
  std::cout << "y=" << y << std::endl;
  std::cout << "y_disc=" << y_disc << std::endl;
  std::cout << "dydx=" << dydx.transpose() << std::endl;
  std::cout << "dydx.norm=" << dydx.norm() << std::endl;

  //TODO: logic for y_disc, y? Now always y_smooth used
  T y_prev;
  if (_trace) { _states.push_back(x); _parameters=p; }
  int i=0;
  do {
    int j=0;
    i++;
    std::cout << "iteration " << i << std::endl;
    y_prev=y;
    double alpha=2.;
    while (y_prev<=y&&alpha>_accuracy) {
      std::cout << "alpha=" << alpha << std::endl;
      j++;
      std::cout << "subiteration " << j << std::endl;
      la::vector_t<T> x_trial=x;
      alpha/=2.;
      x_trial-=alpha*dydx;
      auto [y_disc, y, dydx] = der_objective_t<T>::function_and_derivative(x_trial, p, _smfactor);
    }
    std::cout << "subiteration end" << std::endl;
    x-=alpha*dydx;
    if (_trace) _states.push_back(x);
    auto [y_disc, y, dydx] = der_objective_t<T>::function_and_derivative(x, p, 10);
  } while (dydx.norm()>_accuracy);
  return x;
}


