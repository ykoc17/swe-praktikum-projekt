#pragma once

#include "derivativeMinimizer.hpp"
#include "linearAlgebra.hpp"
#include "derivativeObjective.hpp"

template<typename T>
class adam_minimizer_t : public der_minimizer_t<T> {
    using der_minimizer_t<T>::_states;
    using der_minimizer_t<T>::_parameters; 
    using der_minimizer_t<T>::_accuracy;
    using der_minimizer_t<T>::_trace;
    using der_minimizer_t<T>::_smfactor;
    double _eta;
    double _beta1;
    double _beta2;
    double _epsilon;
    //int n;
public:
    adam_minimizer_t(const T& accuracy, bool trace=false, double smfactor=std::numeric_limits<double>::max());
    la::vector_t<T> run(la::vector_t<T>, const la::vector_t<T>&);
    void set_params(double _eta, double _beta1, double _beta2, double _epsilon) {
        _eta = _eta; _beta1 = _beta1; _beta2 = _beta2; _epsilon = _epsilon;
    }
    //void set_size(int _n) {
    //    n = _n;
    //}
};


template<typename T>
adam_minimizer_t<T>::adam_minimizer_t(const T& accuracy, bool trace, double smfactor) : der_minimizer_t<T>(accuracy, trace, smfactor) {}

template<typename T>
la::vector_t<T> adam_minimizer_t<T>::run(la::vector_t<T> x, const la::vector_t<T>& p) {
    if (_trace) { _states.push_back(x); _parameters=p; }
    int n = x.size();
    auto [y_disc, y, dydx] = der_objective_t<T>::function_and_derivative(x, p, _smfactor);
    la::vector_t<T> vt(n), vt_prev(n);
    la::vector_t<T> st(n), st_prev(n);
    la::vector_t<T> dx(n);
    la::vector_t<T> temp1(n);
    la::vector_t<T> temp2(n);
    for(int i=0;i<n;i++) {vt[i]=0;st[i]=0;}
    do {
        vt_prev = vt;
        st_prev = st;
        vt = _beta1 * vt_prev - (1 - _beta1) * dydx;
        for(int i=0;i<n;i++) {temp1[i]=dydx[i]*dydx[i];} 
        st = _beta2 * st_prev - (1 - _beta2) * temp1;
        for(int i=0;i<n;i++) {temp2[i]=dydx[i]*vt[i]/-sqrt(abs(st[i])+_epsilon);} 
        dx = _eta * temp2;
        x -= dx;
        if (_trace) _states.push_back(x);
        auto [y_disc, y, dydx] = der_objective_t<T>::function_and_derivative(x, p, _smfactor);
    } while (dydx.norm()>_accuracy);
    return x;
}

