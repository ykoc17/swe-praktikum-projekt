#pragma once

#include "minimizer.hpp"

template<typename T>
class der_free_minimizer_t : public minimizer_t<T> {
protected:
    using minimizer_t<T>::_states;
    using minimizer_t<T>::_parameters;
    using minimizer_t<T>::_accuracy;
    using minimizer_t<T>::_trace;

  public:
    der_free_minimizer_t(const T& accuracy, bool trace);
    virtual void plot(const std::string& filename, int i) const; // 1D plot
    virtual void plot(const std::string& filename, int i, int j) const; // 2D plot
};

template<typename T>
der_free_minimizer_t<T>::der_free_minimizer_t(const T& accuracy, bool trace) : minimizer_t<T>(accuracy, trace) {}

template<typename T>
void der_free_minimizer_t<T>::plot(const std::string& filename, int i) const  {
    std::ofstream ofs(filename);
    for (const auto& state : _states) {
        ofs << state(i) << ' ' << der_free_objective_t::function(state,_parameters) << std::endl;
    }
    ofs.close();
}
template<typename T>
void der_free_minimizer_t<T>::plot(const std::string& filename, int i, int j) const {
    std::ofstream ofs(filename);
    for (const auto& state : _states) {
        ofs << state(i) << ' ' << state(j) << ' ' << der_free_objective_t::function(state,_parameters) << std::endl;        }
    ofs.close();
}  
