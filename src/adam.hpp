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
    double _eta;
    double _beta1;
    double _beta2;
    double _epsilon;
    //int n;
public:
    adam_minimizer_t(const T& accuracy, bool trace=false, double smfactor=std::numeric_limits<double>::max());
    la::vector_t<T> run(la::vector_t<T>, const la::vector_t<T>&);
    void set_params(double eta, double beta1, double beta2, double epsilon) {
        _eta = eta; _beta1 = beta1; _beta2 = beta2; _epsilon = epsilon;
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
    std::cout << "x_00= " << x(0) << std::endl;
    //std::cout << "x_01= " << x(1) << std::endl;
    std::cout << "y_0= " << y << std::endl;
    std::cout << "dydx0= " << dydx(0) << std::endl;
    //std::cout << "dydx1= " << dydx(1) << std::endl;
    std::cout << "" << std::endl;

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

        for(int m=0;m<n;m++) {temp2[m]=dydx[m]*vt_hat[m]/sqrt(st_hat[m]+_epsilon);} 
        dx = (-1) * _eta * temp2;
        std::cout << "dx0= " << dx(0) << std::endl;
        //std::cout << "dx1= " << dx(1) << std::endl;
        x -= dx;
        if (_trace) _states.push_back(x);
        auto [y_disc_new, y_new, dydx_new] = der_objective_t<T>::function_and_derivative(x, p, _smfactor);
        dydx = dydx_new;
        std::cout << "x0= " << x(0) << std::endl;
        //std::cout << "x1= " << x(1) << std::endl;
        std::cout << "y_new= " << y_new << std::endl;
        std::cout << "dydx0= " << dydx(0) << std::endl;
        //std::cout << "dydx1= " << dydx(1) << std::endl;
        std::cout << "norm= " << dydx.norm() << std::endl;
        std::cout << "" << std::endl;
        //std::this_thread::sleep_for(std::chrono::milliseconds(200));

    } while (dydx.norm()>_accuracy);
    std::cout << "Number of steps= " << j << std::endl;
    return x;
}

