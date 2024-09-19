/* #include <iostream>
#include <Eigen/Dense>
#include <unsupported/Eigen/NonLinearOptimization>
#include "src/gradientDescent.hpp"
#include "src/adam.hpp"
#include "src/nelderMead.hpp"

// Rosenbrock function
struct RosenbrockFunctor {
    int operator()(const Eigen::VectorXd &x, Eigen::VectorXd &fvec) const {
        fvec(0) = 100 * (x(1) - x(0) * x(0)) * (x(1) - x(0) * x(0)) + (1 - x(0)) * (1 - x(0));
        return 0;
    }
    int inputs() const { return 2; }
    int values() const { return 1; }
};

template<typename Optimizer>
void run_benchmark(const std::string& name, Optimizer& optimizer, Eigen::VectorXd x) {
    auto start = std::chrono::high_resolution_clock::now();
    optimizer.optimize(x);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;

    std::cout << name << ":\n";
    std::cout << "x = [" << x[0] << ", " << x[1] << "]\n";
    std::cout << "f(x) = " << 100 * (x[1] - x[0] * x[0]) * (x[1] - x[0] * x[0]) + (1 - x[0]) * (1 - x[0]) << "\n";
    std::cout << "Time elapsed: " << elapsed.count() << " seconds\n";
    std::cout << "-----------------------------\n";
}

int main() {
    Eigen::VectorXd x(2);
    x << 1.0, 1.0;

    // Define Eigen optimizer
    RosenbrockFunctor functor;
    Eigen::NumericalDiff<RosenbrockFunctor> numDiff(functor);
    Eigen::LevenbergMarquardt<Eigen::NumericalDiff<RosenbrockFunctor>, double> lm(numDiff);
    lm.parameters.maxfev = 1000;
    lm.parameters.xtol = 1e-10;

    // Run benchmarks
    run_benchmark("Eigen Levenberg-Marquardt", lm, x);

    // Define your custom optimizers
    gradientdescent_minimizer_t<double> gradient_descent(0.1, 1e-6, true);
    adam_minimizer_t<double> adam(0.001, 0.9, 0.999, 1e-8, 1e-6, true);
    neldermead_minimizer_t<double> nelder_mead(1.0, 0.5, 2.0, 1e-7, true);

    // Run benchmarks for custom optimizers
    run_benchmark("Gradient Descent", gradient_descent, x);
    run_benchmark("Adam", adam, x);
    run_benchmark("Nelder Mead", nelder_mead, x);

    return 0;
} */

int main() {
    return 0;
}