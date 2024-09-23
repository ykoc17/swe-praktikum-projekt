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
    using der_minimizer_t<T>::_adaptive_sm;
    using der_minimizer_t<T>::_sm_upper_bound;
    using der_minimizer_t<T>::_sm_lower_bound;
    using der_minimizer_t<T>::_sm_update_factor;
  public:
    gradientdescent_minimizer_t(bool trace=false, bool adaptive_sm=false, const T& accuracy=1e-8, T smfactor=std::numeric_limits<T>::max(), T sm_upper_bound=1e3, T sm_lower_bound=1e-5, T sm_update_factor=0.1);
    la::vector_t<T> run(la::vector_t<T> x, const la::vector_t<T>& p, int& steps);
    gradientdescent_minimizer_t& set_accuracy(T accuracy) {
        _accuracy = accuracy;
        return *this;
    }
    gradientdescent_minimizer_t& set_smfactor(T smfactor) {
        _smfactor = smfactor;
        return *this;
    }
    gradientdescent_minimizer_t& set_sm_upper_bound(T sm_upper_bound) {
        _sm_upper_bound = sm_upper_bound;
        return *this;
    }
    gradientdescent_minimizer_t& set_sm_lower_bound(T sm_lower_bound) {
        _sm_lower_bound = sm_lower_bound;
        return *this;
    }
    gradientdescent_minimizer_t& set_sm_update_factor(T sm_update_factor) {
        _sm_update_factor = sm_update_factor;
        return *this;
    }

    T get_accuracy() const {
        return _accuracy;
    }
    T get_smfactor() const {
        return _smfactor;
    }
    T get_sm_upper_bound() const {
        return _sm_upper_bound;
    }
    T get_sm_lower_bound() const {
        return _sm_lower_bound;
    }
    T get_sm_update_factor() const {
        return _sm_update_factor;
    }

};


template<typename T>
gradientdescent_minimizer_t<T>::gradientdescent_minimizer_t(bool trace, bool adaptive_sm, const T& accuracy, T smfactor, T sm_upper_bound, T sm_lower_bound, T sm_update_factor) : der_minimizer_t<T>(accuracy, trace, smfactor, adaptive_sm ,sm_upper_bound, sm_lower_bound, sm_update_factor) {}

template<typename T>
la::vector_t<T> gradientdescent_minimizer_t<T>::run(la::vector_t<T> x, const la::vector_t<T>& p, int& steps) {
  auto [y_disc, y, dydx] = der_objective_t<T>::function_and_derivative(x, p, _smfactor);

  T y_prev;
  if (_trace) { _states.clear(); _states.push_back(x); _parameters=p; }
  int i=0;
  do {
    i++;
    y_prev=y;
    T alpha=2.;
    while (y_prev <= y && alpha > _accuracy) {
      la::vector_t<T> x_trial=x;
      alpha/=2.;
      x_trial-=alpha*dydx;
      auto [y_disc_trial, y_trial, dydx_trial] = der_objective_t<T>::function_and_derivative(x_trial, p, _smfactor);
      y=y_trial;
    }
    x-=alpha*dydx;
    if (_trace) _states.push_back(x);
    auto [y_disc_new, y_new, dydx_new] = der_objective_t<T>::function_and_derivative(x, p, _smfactor);
    dydx=dydx_new;
    
    if (_adaptive_sm) {
      if(_smfactor < _sm_upper_bound) _smfactor *= 1+_sm_update_factor;
    }

    if (i%1000000==0) 
    {
        std::cout << "Number of steps without found minimum: " << i << std::endl;
        std::cout << "y to continue, n to stop: " << std::endl;
        while (true) {
            char c;
            std::cin >> c;
            if (c=='y') break;
            if (c=='n') 
            {
                std::cout << "Minimum not found!" << std::endl;
                return x;
            }
        }
    }
/*         if (i%50==0) {
            std::cout << "Norm of gradient: " << dydx.norm() << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(800));
        } */
  } while (dydx.norm()>_accuracy);
    steps=i;
    return x;
}


