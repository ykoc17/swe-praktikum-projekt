#pragma once

#include "linearAlgebra.hpp"
#include <vector>
#include <fstream>

template<typename T>
class minimizer_t {
  protected:
    T _accuracy;
    la::vector_t<T> _parameters;
    std::vector<la::vector_t<T>> _states;
    bool _trace;

  public:
    minimizer_t(const T& accuracy, bool trace);
    void plot(const std::string& filename, int i) const; // 1D plot
    void plot(const std::string& filename, int i, int j) const; // 2D plot
};

template<typename T>
minimizer_t<T>::minimizer_t(const T& accuracy, bool trace) : _accuracy(accuracy), _trace(trace) {}

/* // 1D plot
template<typename T>
void minimizer_t<T>::plot(const std::string& filename, int i) const {
  std::ofstream ofs(filename);
  for (const auto& state : _states)
    ofs << state(i) << ' ' << objective_t::f(state,_parameters) << std::endl;
  ofs.close();
}

// 2D plot
template<typename T>
void minimizer_t<T>::plot(const std::string& filename, int i, int j) const {
  std::ofstream ofs(filename);
  for (const auto& state : _states)
    ofs << state(i) << ' ' << state(j) << ' ' << objective_t::f(state,_parameters) << std::endl;
  ofs.close();
} */
