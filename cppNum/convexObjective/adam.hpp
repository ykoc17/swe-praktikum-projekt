// This is just a prototype, could be used in future dev
#pragma once

#include "minimizer.hpp"
#include "cppNum/linearAlgebra.hpp"

template<typename T>
class adam_minimizer_t : public minimizer_t<T> {
        using approximation_t<T>::_states;
        using approximation_t<T>::_parameters; 
        using approximation_t<T>::_accuracy;
        using approximation_t<T>::_trace;
        double eta;
        double beta1;
        double beta2;
        double epsilon;
    public:
        adam_minimizer_t(const T& accuracy, bool trace=false);
        la::vector_t<T> run(la::vector_t<T>, const la::vector_t<T>&);
        void set_params(double _eta, double _beta1, double _beta2, double _epsilon) {
            eta = _eta; beta1 = _beta1; beta2 = _beta2; epsilon = _epsilon;
        }
};

#include "objective.hpp"
#include "cppNum/derivative.hpp"

template<typename T>
adam_minimizer_t<T>::adam_minimizer_t(const T& accuracy, bool trace) : minimizer_t<T>(accuracy, trace) {}

template<typename T>
la::vector_t<T> adam_minimizer_t<T>::run(la::vector_t<T> x, const la::vector_t<T>& p) {
    T y = objective_t::f(x,p), y_prev;
    if (_trace) { _states.push_back(x); _parameters=p; }
    la::vector_t<T> dydx = derivative_t::dfdx<objective_t,T>(x,p);
    la::vector_t<T> vt = 0, vt_prev;
    la::vector_t<T> st = 0, st_prev;
    do {
        y_prev = y;
        vt_prev = vt;
        st_prev = st;
        vt = beta1 * vt_prev - (1 - beta1) * dfdx;
        st = beta2 * st_prev - (1 - beta2) * dfdx * dfdx;
        dx = eta * vt / sqrt(st + epsilon) * dfdx;
        x -= dx;
        if (_trace) _states.push_back(x);
        dydx = derivative_t::dfdx<objective_t,T>(x,p);
    } while (dydx.norm()>_accuracy);
}