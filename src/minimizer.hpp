#pragma once

#include "linearAlgebra.hpp"
#include <vector>
#include <fstream>
#include <iostream>

template<typename T>
class minimizer_t {
  protected:
    T _accuracy;
    la::vector_t<T> _parameters;
    std::vector<la::vector_t<T>> _states;
    bool _trace;

  public:
    minimizer_t(const T& accuracy, bool trace);
    virtual void plot(const std::string& filename, int i) const=0; // 1D plot
    virtual void plot(const std::string& filename, int i, int j) const=0; // 2D plot
};

template<typename T>
minimizer_t<T>::minimizer_t(const T& accuracy, bool trace) : _accuracy(accuracy), _trace(trace) {}
