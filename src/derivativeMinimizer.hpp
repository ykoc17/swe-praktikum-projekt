#pragma once

#include "minimizer.hpp"
#include "derivativeObjective.hpp"

template<typename T>
class der_minimizer_t : public minimizer_t<T> {
protected:
    using minimizer_t<T>::_states;
    using minimizer_t<T>::_parameters;
    using minimizer_t<T>::_accuracy;
    using minimizer_t<T>::_trace;
    T _smfactor;
    bool _adaptive_sm;
    T _sm_upper_bound;
    T _sm_lower_bound;
    T _sm_update_factor;

  public:
    der_minimizer_t(const T& accuracy, bool trace, T smfactor=std::numeric_limits<T>::max(), bool adaptive_sm=false, T sm_upper_bound=std::numeric_limits<T>::max(), T sm_lower_bound=std::numeric_limits<T>::min(), T sm_update_factor=0.1);
    virtual void plot(const std::string& filename, int i); // 1D plot
    virtual void plot(const std::string& filename, int i, int j); // 2D plot
};

template<typename T>
der_minimizer_t<T>::der_minimizer_t(const T& accuracy, bool trace, T smfactor, bool adaptive_sm, T sm_upper_bound, T sm_lower_bound, T sm_update_factor) : minimizer_t<T>(accuracy, trace), _smfactor(smfactor), _adaptive_sm(adaptive_sm), _sm_upper_bound(sm_upper_bound), _sm_lower_bound(sm_lower_bound), _sm_update_factor(sm_update_factor) {}


template<typename T>
void der_minimizer_t<T>::plot(const std::string& filename, int i)  {
    std::ofstream ofs(filename);
    for (la::vector_t<T>& state : _states) {
        auto [y_disc, y, dydx] = der_objective_t<T>::function_and_derivative(state, _parameters, _smfactor);
        ofs << state(i) << ' ' << y << std::endl;
    }
    ofs.close();
}
template<typename T>
void der_minimizer_t<T>::plot(const std::string& filename, int i, int j) {
    std::ofstream ofs(filename);
    for (la::vector_t<T>& state : _states) {
        auto [y_disc, y, dydx] = der_objective_t<T>::function_and_derivative(state, _parameters, _smfactor);
        ofs << state(i) << ' ' << state(j) << ' ' << y << std::endl;        }
    ofs.close();
} 