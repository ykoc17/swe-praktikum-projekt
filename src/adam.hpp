#pragma once

#include "derivativeMinimizer.hpp"
#include "linearAlgebra.hpp"
#include "derivativeObjective.hpp"
#include <thread>
#include <chrono>

template<typename T>
class adam_minimizer_t : public der_minimizer_t<T> {
    using der_minimizer_t<T>::_states;
    using der_minimizer_t<T>::_parameters; 
    using der_minimizer_t<T>::_accuracy;
    using der_minimizer_t<T>::_trace;
    using der_minimizer_t<T>::_smfactor;
    using der_minimizer_t<T>::_adaptive_sm;
    using der_minimizer_t<T>::_sm_upper_bound;
    using der_minimizer_t<T>::_sm_lower_bound;
    using der_minimizer_t<T>::_sm_update_factor;
    T _eta;
    T _beta1;
    T _beta2;
    T _epsilon;
    //int n;
public:
    adam_minimizer_t(bool trace=false, bool adaptive_sm=false, const T& accuracy=1e-8,  T smfactor=std::numeric_limits<T>::max(),  T sm_upper_bound=1e10, T sm_lower_bound=1e-8, T sm_update_factor=0.1);
    la::vector_t<T> run(la::vector_t<T> x, const la::vector_t<T>& p, int& steps);
    adam_minimizer_t& set_params(T eta, T beta1, T beta2, T epsilon) {
        _eta = eta; _beta1 = beta1; _beta2 = beta2; _epsilon = epsilon;
        return *this;
    }
    adam_minimizer_t& set_accuracy(T accuracy) {
        _accuracy = accuracy;
        return *this;
    }
    adam_minimizer_t& set_smfactor(T smfactor) {
        _smfactor = smfactor;
        return *this;
    }
    adam_minimizer_t& set_sm_upper_bound(T sm_upper_bound) {
        _sm_upper_bound = sm_upper_bound;
        return *this;
    }
    adam_minimizer_t& set_sm_lower_bound(T sm_lower_bound) {
        _sm_lower_bound = sm_lower_bound;
        return *this;
    }
    adam_minimizer_t& set_sm_update_factor(T sm_update_factor) {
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
adam_minimizer_t<T>::adam_minimizer_t(bool trace, bool adaptive_sm, const T& accuracy,  T smfactor,  T sm_upper_bound, T sm_lower_bound, T sm_update_factor) : der_minimizer_t<T>(accuracy, trace, smfactor, adaptive_sm, sm_upper_bound, sm_lower_bound, sm_update_factor) {}

template<typename T>
la::vector_t<T> adam_minimizer_t<T>::run(la::vector_t<T> x, const la::vector_t<T>& p, int& steps) {
    if (_trace) { _states.clear(); _states.push_back(x); _parameters=p; }
    int n = x.size();
    auto [y_disc, y, dydx] = der_objective_t<T>::function_and_derivative(x, p, _smfactor);

    la::vector_t<T> vt(n), vt_prev(n), vt_hat(n);
    la::vector_t<T> st(n), st_prev(n), st_hat(n);
    la::vector_t<T> dx(n);
    la::vector_t<T> temp1(n);
    la::vector_t<T> temp2(n);
    int j=0;
    for(int i=0;i<n;i++) {vt[i]=0;st[i]=0;}
    do {
        j++;
        vt_prev = vt;
        st_prev = st;
        vt = _beta1 * vt_prev + (1 - _beta1) * dydx;
        for(int m=0;m<n;m++) {temp1[m]=dydx[m]*dydx[m];} 
        st = _beta2 * st_prev + (1 - _beta2) * temp1;
        for(int m=0;m<n;m++) {vt_hat[m]=vt[m]/(1-pow(_beta1,j));}
        for(int m=0;m<n;m++) {st_hat[m]=st[m]/(1-pow(_beta2,j));}

        for(int m=0;m<n;m++) {temp2[m]=vt_hat[m]/(sqrt(st_hat[m])+_epsilon);} 
        dx = _eta * temp2;
        x -= dx;

        if (_adaptive_sm) {
            // Update the smoothing factor based on the momentum
            T momentum_norm = vt.norm();
            _smfactor = std::max(_smfactor * 1-_sm_update_factor, _sm_lower_bound); // Decrease geometrically, but not below a threshold
            if (momentum_norm > 1.0) {
                if(_smfactor < _sm_upper_bound) _smfactor *= 1+_sm_update_factor; // Sharpen the smoothing factor if momentum is large
            } else {
                _smfactor *= 1-_sm_update_factor; // Smooth the smoothing factor if momentum is small
            }
        }

        if (_trace) _states.push_back(x);
        auto [y_disc_new, y_new, dydx_new] = der_objective_t<T>::function_and_derivative(x, p, _smfactor);
        dydx = dydx_new;
        if (j%1000000==0) 
        {
            std::cout << "Number of steps without found minimum: " << j << std::endl;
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
/*         if (j%100==0) {
            std::cout << "Norm of gradient: " << dydx.norm() << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(800));
        } */
    } while (dydx.norm()>_accuracy);
    steps = j;
    return x;
}

