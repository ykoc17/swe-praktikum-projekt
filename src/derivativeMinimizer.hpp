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
    double _smfactor;

  public:
    der_minimizer_t(const T& accuracy, bool trace, double smfactor=std::numeric_limits<double>::max());
    virtual void plot(const std::string& filename, int i) const; // 1D plot
    virtual void plot(const std::string& filename, int i, int j) const; // 2D plot
};

template<typename T>
der_minimizer_t<T>::der_minimizer_t(const T& accuracy, bool trace, double smfactor) : minimizer_t<T>(accuracy, trace), _smfactor(smfactor) {}


template<typename T>
void der_minimizer_t<T>::plot(const std::string& filename, int i) const  {
    std::ofstream ofs(filename);
    for (const auto& state : _states) {
        auto [y_disc, y, dydx] = der_objective_t<T>::function_and_derivative(state, _parameters, _smfactor);
        ofs << state(i) << ' ' << y << std::endl;
    }
    ofs.close();
}
template<typename T>
void der_minimizer_t<T>::plot(const std::string& filename, int i, int j) const {
    std::ofstream ofs(filename);
    for (const auto& state : _states) {
        auto [y_disc, y, dydx] = der_objective_t<T>::function_and_derivative(state, _parameters, _smfactor);
        ofs << state(i) << ' ' << state(j) << ' ' << y << std::endl;        }
    ofs.close();
} 