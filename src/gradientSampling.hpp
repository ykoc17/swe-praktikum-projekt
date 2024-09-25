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
    T beta;    // from (0,1]
    T gamma;   // from (0,1]
    // sampling radius tolerence
    T r_opt;   // epsilon_opt
    // reduction factors
    T theta_r;
    T theta_v;
    T max_smfactor = std::numeric_limits<T>::max();
  public:
    gradientsampling_minimizer_t(const T& accuracy, bool trace=false, T smfactor=std::numeric_limits<T>::max());
    la::vector_t<T> run(la::vector_t<T> x, const la::vector_t<T>& p, int& steps);
    void set_params(T _beta, T _gamma, T _r_opt, T _theta_r, T _theta_v) {
        beta = _beta; gamma = _gamma; r_opt = _r_opt; theta_r = _theta_r; theta_v = _theta_v;
    }
};

template<typename T>
la::vector_t<T> compute_convex_combination(const la::vector_t<la::vector_t<T>>& gradients) {
    int m = gradients.size();
    int dim = gradients[0].size();
    la::vector_t<T> g_k(dim);
    g_k = gradients[0];
    for (int i=0; i<dim; i++) {
        T temp = 0;
        for (int j=0; j<m; j++) {
            temp += gradients[j][i];
        g_k[i] = temp/m;
        }
    }
    return g_k;
}

template<typename T>
gradientsampling_minimizer_t<T>::gradientsampling_minimizer_t(const T& accuracy, bool trace, T smfactor): der_minimizer_t<T>(accuracy, trace, smfactor) {}

template<typename T>
la::vector_t<T> gradientsampling_minimizer_t<T>::run(la::vector_t<T> x, const la::vector_t<T>& p, int& steps) {
    if (_trace) { _states.clear(); _states.push_back(x); _parameters=p; }
    int n = x.size();
    int m = n+1;    // sample size
    auto [y_disc, y, dydx] = der_objective_t<T>::function_and_derivative(x, p, _smfactor);
    // f muss bei x0 diff-bar sein
    if (!dydx.allFinite()) {
        std::cout << "f is not differentiable in x0" << std::endl;
        return x;
    }   

    la::vector_t<T> x_k = x;    
    la::vector_t<T> x_k_new;
    T y_disc_new; T y_new; T dydx_new;
    T r_k = 5; T r_k_new;  // sample radius
    T v_k = 5; T v_k_new; // stationarity target
    // Rosenbrock: r_k = 0.1; v_k = 10.0;
    T t_k;
    la::vector_t<la::vector_t<T>> samples(m);  // Create a vector of size m
    for (int i = 0; i < m; ++i) {
        samples[i].resize(n);  // Initialize each inner vector with size n
    }
    la::vector_t<la::vector_t<T>> sample_gradients(m);
    for (int i = 0; i < m; ++i) {
        sample_gradients[i].resize(n); 
    }

    int j = 0;
    for (int k=0; ;k++) {
        j++;
        auto [y_disc_k, y_k, dydx_k] = der_objective_t<T>::function_and_derivative(x_k, p, _smfactor);
        //std::cout << "Norm of gradient: " << dydx_k.norm() << std::endl;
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
            auto [y_disc, y, dydx] = der_objective_t<T>::function_and_derivative(samples[i], p, _smfactor);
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
        T norm_g_k = g_k.norm();
        if (norm_g_k <= _accuracy && r_k <= r_opt) {
            steps = j;
            return x_k;
        }
        
        if (norm_g_k <= v_k){
            v_k_new = theta_v * v_k;
            r_k_new = theta_r * r_k;
            t_k = 0;
        } else {
            v_k_new = v_k;
            r_k_new = r_k;
            for (int i=0; ; i++) {
                t_k = pow(gamma,i);
                x_k_new = x_k-t_k*g_k;
                auto [y_disc_new, y_new, dydx_new] = der_objective_t<T>::function_and_derivative(x_k_new, p, _smfactor);
                if (y_new <= (y_k - beta*t_k*norm_g_k*norm_g_k)) {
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
                auto [y_disc_new, y_new, dydx_new] = der_objective_t<T>::function_and_derivative(x_k_new, p, _smfactor);
                temp = x_k - t_k * g_k * x_k_new; 
            } while ((y_new >= y_k-beta*t_k*norm_g_k*norm_g_k) && (temp.norm() > std::min(t_k,r_k)*norm_g_k));
        }
        //std::cout << x_k << std::endl;
        x_k = x_k_new;
        v_k = v_k_new;
        r_k = r_k_new;
        if (_trace) {_states.push_back(x_k);}
        //std::this_thread::sleep_for(std::chrono::seconds(1));
        
        if (j%10000==0) 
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
                    return x_k;
                }
            }
        }
    }
}

