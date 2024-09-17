#pragma once

#include "derivativeMinimizer.hpp"
#include "derivativeObjective.hpp"
#include "linearAlgebra.hpp"
#include <random>
#include <Eigen/Dense>
#include <algorithm>
#include <cmath>
#include <thread>
#include <chrono>


template<typename T>
class gradientsampling_minimizer_t: public der_minimizer_t<T> {
    using der_minimizer_t<T>::_states;
    using der_minimizer_t<T>::_parameters;
    using der_minimizer_t<T>::_accuracy;    //v_opt
    using der_minimizer_t<T>::_trace;
    using der_minimizer_t<T>::_smfactor;
    // search parameters
    double beta;    // from (0,1]
    double gamma;   // from (0,1]
    // sampling radius tolerence
    double r_opt;   // epsilon_opt
    // reduction factors
    double theta_r;
    double theta_v;
    double max_smfactor = std::numeric_limits<double>::max();
  public:
    gradientsampling_minimizer_t(const T& accuracy, bool trace=false, double smfactor=std::numeric_limits<double>::max());
    la::vector_t<T> run(la::vector_t<T>, const la::vector_t<T>&);
    void set_params(double _beta, double _gamma, double _r_opt, double _theta_r, double _theta_v) {
        beta = _beta; gamma = _gamma; r_opt = _r_opt; theta_r = _theta_r; theta_v = _theta_v;
    }
};

template<typename T>
la::vector_t<T> compute_convex_combination(const la::vector_t<la::vector_t<T>>& gradients) {
    int m = gradients.size();
    int dim = gradients[0].size();

    // Create a random generator for convex combination coefficients
    std::random_device _rd;
    std::mt19937 gen(_rd());
    std::uniform_real_distribution<> dist(0.0, 1.0);

    // Random convex coefficients (weights) that sum to 1
    la::vector_t<T> weights(m);
    double sum_weights = 0.0;

    for (int i=0; i<m; ++i) {
        weights[i] = dist(gen);
        sum_weights += weights[i];
    }
    for (int i=0; i<m; ++i){
        weights[i] /= sum_weights;  // Normalize to ensure they sum to 1
    }

    // Compute the convex combination of the gradients
    la::vector_t<T> convex_combination(dim);
    for (int i=0; i<dim; ++i) {
        convex_combination[i] = 0;
    }
    for (int i=0; i<dim; ++i) {
        convex_combination += weights[i] * gradients[i];
    }
    return convex_combination;
}
/*
template<typename T>
bool comparePoints(const la::vector_t<T> &a, const la::vector_t<T> &b) {
    return (a.x() < b.x()) || (a.x() == b.x() && a.y() < b.y());
}
template<typename T>
double cross(const la::vector_t<T> &O, const la::vector_t<T> &A, const la::vector_t<T> &B) {
    return (A.x() - O.x()) * (B.y() - O.y()) - (A.y() - O.y()) * (B.x() - O.x());
}
template<typename T>
la::vector_t<la::vector_t<T>> computeConvexHull(const la::vector_t<la::vector_t<T>> &points) {
    la::vector_t<la::vector_t<T>> sortedPoints = points;
    // Sort the points lexicographically
    std::sort(sortedPoints.begin(), sortedPoints.end(), comparePoints);

    la::vector_t<la::vector_t<T>> hull;

    // Construct the lower hull
    for (const auto &point : sortedPoints) {
        while (hull.size() >= 2 && cross(hull[hull.size() - 2], hull[hull.size() - 1], point) <= 0) {
            hull.pop_back();
        }
        hull.push_back(point);
    }

    // Construct the upper hull
    size_t lowerHullSize = hull.size();
    for (int i = sortedPoints.size() - 1; i >= 0; --i) {
        while (hull.size() > lowerHullSize && cross(hull[hull.size() - 2], hull[hull.size() - 1], sortedPoints[i]) <= 0) {
            hull.pop_back();
        }
        hull.push_back(sortedPoints[i]);
    }

    // Remove the last point since it's the same as the first point
    hull.pop_back();
    return hull;
}*/

template<typename T>
gradientsampling_minimizer_t<T>::gradientsampling_minimizer_t(const T& accuracy, bool trace, double smfactor): der_minimizer_t<T>(accuracy, trace, smfactor) {}

template<typename T>
la::vector_t<T> gradientsampling_minimizer_t<T>::run(la::vector_t<T> x, const la::vector_t<T>& p) {
    if (_trace) { _states.clear(); _states.push_back(x); _parameters=p; }
    int n = x.size();
    int m = n+1;    // sample size
    auto [y_disc, y, dydx] = der_objective_t<T>::function_and_derivative(x, p, max_smfactor);
    // f muss bei x0 diff-bar sein
    if (!dydx.allFinite()) {
        std::cout << "f is not differentiable in x0" << std::endl;
        exit(0);
    }   

    la::vector_t<T> x_k = x;    
    la::vector_t<T> x_k_new;
    double y_disc_new; double y_new; double dydx_new;
    double r_k = 2.0; double r_k_new;  // sample radius
    double v_k = 2.0; double v_k_new; // stationarity target
    double t_k;
    la::vector_t<la::vector_t<T>> samples(m);  // Create a vector of size m
    for (int i = 0; i < m; ++i) {
        samples[i].resize(n);  // Initialize each inner vector with size n
    }
    la::vector_t<la::vector_t<T>> sample_gradients(m);
    for (int i = 0; i < m; ++i) {
        sample_gradients[i].resize(n); 
    }

    for (int k=0; ;k++) {
        auto [y_disc_k, y_k, dydx_k] = der_objective_t<T>::function_and_derivative(x_k, p, max_smfactor);
        // independently sample around x_k
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<> dis(-r_k,r_k);
        //std::cout << "samples" << std::endl;
        for (int i=0; i<m; i++) {
            for (int j=0; j<n; j++){
                samples[i][j] = x_k[j] + dis(gen);
                //std::cout << samples[i][j] << std::endl;
            }
        }
        //std::cout << "gradients" << std::endl;
        for (int i=0; i<m; i++) {
            auto [y_disc, y, dydx] = der_objective_t<T>::function_and_derivative(samples[i], p, max_smfactor);
            sample_gradients[i] = dydx;
            //std::cout << sample_gradients[i] << std::endl;
        
        }
        la::vector_t<T> g_k = compute_convex_combination(sample_gradients);
        /*la::vector_t<la::vector_t<T>> G_k = computeConvexHull(sample_gradients);
        la::vector_t<T> g_k = G_k[0];
        for (auto g : G_k) {
            if (pow(g.norm(),2) < pow(g_k.norm(),2)) {
                g_k = g;
            }
        }*/
        // check termination conditions
        double norm_g_k = g_k.norm();
        if (norm_g_k <= _accuracy && r_k <= r_opt) {
            return x_k;
        }
        
        if ( norm_g_k <= v_k){
            v_k_new = theta_v * v_k;
            r_k_new = theta_r * r_k;
            t_k = 0;
        } else {
            v_k_new = v_k;
            r_k_new = r_k;
            for (int i=0; ; i++) {
                t_k = pow(gamma,i);
                x_k_new = x_k-t_k*g_k;
                auto [y_disc_new, y_new, dydx_new] = der_objective_t<T>::function_and_derivative(x_k_new, p, max_smfactor);
                if (y_disc_new >= (y_disc_k - beta*t_k*norm_g_k*norm_g_k)) {
                    t_k /= gamma;
                    break;
                }
            }
        }
        //std::cout << t_k << std::endl;
        //check if f is differentiable at x_k_new
        if (std::isfinite(dydx_new)) {
            x_k_new = x_k - t_k * g_k;
        } else {
            std::random_device _rd;
            std::mt19937 gen(_rd());
            std::uniform_real_distribution<> dis(-r_k_new, r_k_new);
            la::vector_t<T> temp;
            do {
                for (int i=0; i<n; i++) {
                    x_k_new[i] = x_k[i] + dis(gen);
                }
                auto [y_disc_new, y_new, dydx_new] = der_objective_t<T>::function_and_derivative(x_k_new, p, max_smfactor);
                temp = x_k - t_k * g_k * x_k_new; 
            } while ((y_disc_new >= y_disc_k-beta*t_k*norm_g_k*norm_g_k) && (temp.norm() > std::min(t_k,r_k)*norm_g_k));
        }
        std::cout << x_k << std::endl;
        x_k = x_k_new;
        v_k = v_k_new;
        r_k = r_k_new;
        if (_trace) {_states.push_back(x_k);}
        //std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

