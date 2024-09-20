#include <iostream>
#include <cmath>
#include "gradientDescent.hpp"
#include "gradientSampling.hpp"
#include "adam.hpp"
#include "neldermead.hpp"

double rastrigin(const double* x, int n) {
    double result = 10 * n;
    for (int i = 0; i < n; i++) {
        result += (x[i] * x[i] - 10 * std::cos(2 * M_PI * x[i]));
    }
    return result;
}

void test_gd_rastrigin() {
    int n = 2;
    double x[n] = { 1.0,1.0 };
    double learning_rate = 0.01;
    int max_iterations = 1000;

    GradientDescent gd(learning_rate, max_iterations);
    double result = gd.optimize(rastrigin, x, n);
    std::cout << "gd_result of rastrigin: " << result << std::endl;

}

void test_adam_rastrigin() {
    int n = 2;
    double x[n] = { 1.0,1.0 };
    int max_iterations = 1000;

    Adam adam(max_iterations);
    double result = adam.optimize(rastrigin, x, n);
    std::cout << "adam_result of rastrigin: " << result << std::endl;

}

void test_gs_rastrigin() {
    int n = 2;
    double x[n] = { 1.0,1.0 };
    int max_iterations = 1000;

    GradientSampling gs(max_iterations);
    double result = gs.optimize(rastrigin, x, n);
    std::cout << "gs_result of rastrigin: " << result << std::endl;

}

void test_nm_rastrigin() {
    int n = 2;
    double x[n] = { 1.0,1.0 };
    int max_iterations = 1000;

    NelderMead nm(max_iterations);
    double result = nm.optimize(rastrigin, x, n);
    std::cout << "nm_result of rastrigin: " << result << std::endl;

}

int main() {
    test_gd_rastrigin();
    test_adam_rastrigin();
    test_gs_rastrigin();
    test_nm_rastrigin();

    return 0;
}