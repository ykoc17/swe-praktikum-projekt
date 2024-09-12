#pragma once

#include <cmath>
#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include "src/minimizer.hpp"
#include "linearAlgebra.hpp"
#include "derivativeFreeObjective.hpp"

template <typename T>
class neldermead_minimizer_t : public minimizer_t<T> {
    using minimizer_t<T>::_states;
    using minimizer_t<T>::_parameters;
    using minimizer_t<T>::_accuracy;
    using minimizer_t<T>::_trace;
    double alpha_;  // Reflection coefficient
    double beta_;   // Contraction coefficient
    double gamma_;  // Expansion coefficient
public:
    neldermead_minimizer_t(double alpha = 1.0, double beta = 0.5, double gamma = 2.0, const T& accuracy = 1e-6, bool trace = false);
    la::vector_t<T> run(la::vector_t<T>, const la::vector_t<T>&);
    void plot(const std::string& filename, int i) const override  {
        std::ofstream ofs(filename);
        for (const auto& state : _states) {
            ofs << state(i) << ' ' << der_free_objective_t::function(state,_parameters) << std::endl;
        }
        ofs.close();
    }
    void plot(const std::string& filename, int i, int j) const override {
        std::ofstream ofs(filename);
        for (const auto& state : _states) {
            ofs << state(i) << ' ' << state(j) << ' ' << der_free_objective_t::function(state,_parameters) << std::endl;        }
        ofs.close();
    }   

};

template<typename T>
neldermead_minimizer_t<T>::neldermead_minimizer_t(double alpha, double beta, double gamma, const T& accuracy, bool trace) : minimizer_t<T>(accuracy, trace), alpha_(alpha), beta_(beta), gamma_(gamma) {}

template<typename T>
la::vector_t<T> neldermead_minimizer_t<T>::run(la::vector_t<T> x, const la::vector_t<T>& p) {
    if (_trace) { _states.push_back(x); _parameters=p; }
    const int n = x.size();
    std::vector<la::vector_t<T>> simplex(n + 1, x);
    la::vector_t<T> values(n + 1);

    // Initialize the simplex
    for (int i = 0; i < n; ++i) {
        simplex[i][i] += 1.0;
    }

    // Evaluate the objective function for each vertex of the simplex
    for (int i = 0; i <= n; ++i) {
        values[i] = der_free_objective_t::function(simplex[i], p);
    }

    while (true) {
        // Sort the simplex vertices based on their function values
        std::vector<int> sorted_indices(n + 1);  // Use std::vector for sorted indices

        std::iota(sorted_indices.begin(), sorted_indices.end(), 0);
        std::sort(sorted_indices.begin(), sorted_indices.end(),
                [&](int i, int j) { return values[i] < values[j]; });
        
        // Calculate the centroid of the best n vertices
        la::vector_t<T> centroid(n);
        centroid.setZero();  // Initialize centroid to zero
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                centroid[j] += simplex[sorted_indices[i]][j];
            }
        }
        centroid /= n;  // Average to get the centroid

        // Reflection
        la::vector_t<T> reflected = centroid + alpha_ * (centroid - simplex[sorted_indices[n]]);
        T reflected_value = der_free_objective_t::function(reflected, p);

        if (reflected_value < values[sorted_indices[0]]) {
            // Expansion
            la::vector_t<T> expanded = centroid + gamma_ * (reflected - centroid);
            T expanded_value = der_free_objective_t::function(expanded, p);

            if (expanded_value < reflected_value) {
                simplex[sorted_indices[n]] = expanded;
                values[sorted_indices[n]] = expanded_value;
            } else {
                simplex[sorted_indices[n]] = reflected;
                values[sorted_indices[n]] = reflected_value;
            }
        } else if (reflected_value < values[sorted_indices[n - 1]]) {
            simplex[sorted_indices[n]] = reflected;
            values[sorted_indices[n]] = reflected_value;
        } else {
            // Contraction
            la::vector_t<T> contracted = centroid + beta_ * (simplex[sorted_indices[n]] - centroid);
            T contracted_value = der_free_objective_t::function(contracted, p);

            if (contracted_value < values[sorted_indices[n]]) {
                simplex[sorted_indices[n]] = contracted;
                values[sorted_indices[n]] = contracted_value;
            } else {
                // Shrink
                for (int i = 1; i <= n; ++i) {
                    simplex[sorted_indices[i]] = simplex[sorted_indices[0]] +
                                                    beta_ * (simplex[sorted_indices[i]] - simplex[sorted_indices[0]]);
                    values[sorted_indices[i]] = der_free_objective_t::function(simplex[sorted_indices[i]], p);
                }
            }
        }

        if (_trace) { _states.push_back(simplex[sorted_indices[0]]); }

        // Check termination condition
        T max_diff = 0.0;
        for (int i = 0; i < n; ++i) {
            max_diff = std::max(max_diff, std::abs(simplex[sorted_indices[n]][i] - simplex[sorted_indices[0]][i]));
        }
        if (max_diff < 1e-6) {
            break;
        }
    }

    // Update the input vector with the best solution
    x = simplex[0];
    return x;
}