// This is just a prototype, could be used in future dev
#pragma once

#include "minimizer.hpp"
#include "cppNum/linearAlgebra.hpp"

namespace co {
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
            //int n;
        public:
            adam_minimizer_t(const T& accuracy, bool trace=false);
            la::vector_t<T> run(la::vector_t<T>, const la::vector_t<T>&);
            void set_params(double _eta, double _beta1, double _beta2, double _epsilon) {
                eta = _eta; beta1 = _beta1; beta2 = _beta2; epsilon = _epsilon;
            }
            //void set_size(int _n) {
            //    n = _n;
            //}
    };

}

#include "objective.hpp"
#include "cppNum/derivative.hpp"
namespace co {

    template<typename T>
    adam_minimizer_t<T>::adam_minimizer_t(const T& accuracy, bool trace) : minimizer_t<T>(accuracy, trace) {}

    template<typename T>
    la::vector_t<T> adam_minimizer_t<T>::run(la::vector_t<T> x, const la::vector_t<T>& p) {
        if (_trace) { _states.push_back(x); _parameters=p; }
        int n = x.size();
        la::vector_t<T> dydx = derivative_t::dfdx<objective_t,T>(x,p);
        la::vector_t<T> vt(n), vt_prev(n);
        la::vector_t<T> st(n), st_prev(n);
        la::vector_t<T> dx(n);
        la::vector_t<T> temp1(n);
        la::vector_t<T> temp2(n);
        for(int i=0;i<n;i++) {vt[i]=0;st[i]=0;}
        do {
            vt_prev = vt;
            st_prev = st;
            vt = beta1 * vt_prev - (1 - beta1) * dydx;
            for(int i=0;i<n;i++) {temp1[i]=dydx[i]*dydx[i];} 
            st = beta2 * st_prev - (1 - beta2) * temp1;
            for(int i=0;i<n;i++) {temp2[i]=dydx[i]*vt[i]/-sqrt(abs(st[i])+epsilon);} 
            dx = eta * temp2;
            x -= dx;
            if (_trace) _states.push_back(x);
            dydx = derivative_t::dfdx<objective_t,T>(x,p);
            std::cout << "x=" << x << std::endl;
        } while (dydx.norm()>_accuracy);
        return x;
    }

}