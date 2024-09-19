#include <iostream>
/* #include <Eigen/Dense> */
#include <chrono>

/* #include <unsupported/Eigen/NonLinearOptimization> */

#include "src/gradientDescent.hpp"
#include "src/adam.hpp"
#include "src/nelderMead.hpp"
#include "src/gradientSampling.hpp"
#include "src/linearAlgebra.hpp"

#include "apps/quadratic/quadratic.hpp"


/* // 1D Quadratic function x*x
struct QuadraticFunctor {
    int operator()(const Eigen::VectorXd &x, Eigen::VectorXd &fvec) const {
        fvec(0) = 100 * x(0) * x(0);
        return 0;
    }
    int inputs() const { return 2; }
    int values() const { return 1; }
}; */

template<typename Optimizer, typename T>
void run_benchmark_custom(const std::string& opt_name, Optimizer& optimizer, la::vector_t<T> x, const la::vector_t<T>& p) {
    auto start = std::chrono::high_resolution_clock::now();
    int n;
    x=optimizer.run(x,p,n);
    optimizer.plot("steps_" + opt_name + ".plt",0);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    std::cout << opt_name << ":\n";
    std::cout << "Time elapsed: " << elapsed.count() << " seconds\n";
    std::cout << "Number of steps: " << n << std::endl;
    std::cout << "-----------------------------\n";
}

/* template<typename Optimizer, typename T>
void run_benchmark_eigen(const std::string& name, Optimizer& optimizer, Eigen::VectorXd x) {
    auto start = std::chrono::high_resolution_clock::now();
    optimizer.optimize(x);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;

    std::cout << name << ":\n";
    std::cout << "x = [" << x[0] << ", " << x[1] << "]\n";
    std::cout << "f(x) = " << 100 * x[0] * x[0] << "\n";
    std::cout << "Time elapsed: " << elapsed.count() << " seconds\n";
    std::cout << "-----------------------------\n";
} */

int main() {
    using T = double;
    Eigen::VectorXd x_eigen(2);
    x_eigen << 5.0, 10.0;
    la::vector_t<T> x(2);
    x << 5.0, 10.0;

    la::vector_t<T> p(1);
    p << 100;

/*     // Define optimizers
    QuadraticFunctor functor;
    Eigen::NumericalDiff<QuadraticFunctor> numDiff(functor);
    Eigen::LevenbergMarquardt<Eigen::NumericalDiff<QuadraticFunctor>, T> lm(numDiff);
    lm.parameters.maxfev = 1000;
    lm.parameters.xtol = 1e-8; */

    gradientdescent_minimizer_t<T> gradient_descent(true, false);
    gradient_descent.set_accuracy(1e-8).set_smfactor(0.5);
    adam_minimizer_t<T> adam(true, false);
    adam.set_params(0.1, 0.9, 0.999, 1e-8).set_accuracy(1e-8).set_smfactor(0.5);
    gradientsampling_minimizer_t<T> gradient_sampling(1e-5, false, 0.5);
    gradient_sampling.set_params(0.9, 0.99, 2.5, 0.6, 0.7);
    neldermead_minimizer_t<T> nelder_mead(1.0, 0.5, 2.0, 1e-8, true);

    // Run benchmarks for custom optimizers
    std::cout << "x = [" << x[0] << ", " << x[1] << "]\n";
    std::cout << "f(x) = " << 100 * x[0] * x[0] << "\n";
    std::cout << "-----------------------------\n";
    //run_benchmark_eigen("Eigen Levenberg-Marquardt", lm, x_eigen);
    run_benchmark_custom("Gradient Descent", gradient_descent, x, p);
    run_benchmark_custom("Adam", adam, x, p);
    run_benchmark_custom("Nelder Mead", nelder_mead, x, p);
    run_benchmark_custom("Gradient Sampling", gradient_sampling, x, p);

    return 0;
}