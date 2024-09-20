#include <iostream>
#include <cmath>
#include "gradientDescent.hpp"
#include "gradientSampling.hpp"
#include "adam.hpp"
#include "neldermead.hpp"

double ackley(const double* x, int n) {
    double sum1 = 0.0, sum2 = 0.0;
    for (int i = 0; i < n; i++) {
        sum1 += x[i] * x[i];
        sum2 += std::cos(2 * M_PI * x[i]);
    }
    return -20.0 * std::exp(-0.2 * std::sqrt(sum1 / n)) - std::exp(sum2 / n) + 20 + M_E;
}

void test_gd_ackley() {
    int n = 2;
    double x[n] = { 1.0,1.0 };
    double learning_rate = 0.01;
    int max_iterations = 1000;

    GradientDescent gd(learning_rate, max_iterations);
    double result = gd.optimize(ackley, x, n);
    std::cout << "gd_result of ackley: " << result;

}

void test_adam_ackley() {
    int n = 2;
    double x[n] = { 1.0,1.0 };
    int max_iterations = 1000;

    Adam adam(max_iterations);
    double result = adam.optimize(ackley, x, n); 
    std::cout << "adam_result of ackley: " << result;

}

void test_gs_ackley() {
    int n = 2;
    double x[n] = { 1.0,1.0 };
    int max_iterations = 1000;

    GradientSampling gs(max_iterations);
    double result = gs.optimize(ackley, x, n);
    std::cout << "gs_result of ackley: " << result;

}

void test_nm_ackley() {
    int n = 2;
    double x[n] = { 1.0,1.0 };
    int max_iterations = 1000;

    NelderMead nm(max_iterations);
    double result = nm.optimize(ackley, x, n);
    std::cout << "nm_result of ackley: " << result;

}

int main() {
    test_gd_ackley();
    test_adam_ackley();
    test_gs_ackley();
    test_nm_ackley();
    return 0;
}