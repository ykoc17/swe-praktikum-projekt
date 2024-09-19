#include <iostream>
#include <chrono>
#include <Eigen/Dense>
#include <unsupported/Eigen/NonLinearOptimization>
#include <unsupported/Eigen/NumericalDiff>
#include <papi.h>

#include "src/gradientDescent.hpp"
#include "src/adam.hpp"
#include "src/nelderMead.hpp"
#include "src/gradientSampling.hpp"
#include "src/linearAlgebra.hpp"

#include "apps/quadratic/quadratic.hpp"


// Functor for 1D Quadratic function x*x
struct QuadraticFunctor {
    // Required typedefs and constants
    typedef double Scalar;
    typedef Eigen::VectorXd InputType;
    typedef Eigen::VectorXd ValueType;
    typedef Eigen::MatrixXd JacobianType;

    enum {
        InputsAtCompileTime = 1,
        ValuesAtCompileTime = 1
    };

    // Number of inputs
    int inputs() const { return 1; }
    // Number of values
    int values() const { return 1; }

    // Operator to compute the function value
    int operator()(const Eigen::VectorXd &x, Eigen::VectorXd &fvec) const {
        assert(x.size() == 1);
        fvec(0) = x(0) * x(0);
        return 0;
    }
};

template<typename Optimizer, typename T>
void run_benchmark(const std::string& opt_name, Optimizer& optimizer, la::vector_t<T> x, const la::vector_t<T>& p, const std::string& msg="") {
    int n;

    auto start = std::chrono::high_resolution_clock::now();
    x=optimizer.run(x,p,n);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;

    // Start counting FLOPs
    float real_time_start, proc_time_start, mflops_start;
    long long flops_start;
    if (PAPI_flops(&real_time_start, &proc_time_start, &flops_start, &mflops_start) != PAPI_OK) {
        std::cerr << "PAPI_flops start error!" << std::endl;
    }
    x=optimizer.run(x,p,n);
    // Stop counting FLOPs
    float real_time_end, proc_time_end, mflops_end;
    long long flops_end;
    if (PAPI_flops(&real_time_end, &proc_time_end, &flops_end, &mflops_end) != PAPI_OK) {
        std::cerr << "PAPI_flops end error!" << std::endl;
    }

    optimizer.plot("steps_" + opt_name + ".plt",0);

    std::cout << opt_name << ":\n";
    if (msg!="") std::cout << msg << std::endl;
    std::cout << "Time elapsed: " << elapsed.count() << " seconds\n";
    std::cout << "Total FLOPs: " << flops_end - flops_start << std::endl;
    std::cout << "Number of steps: " << n << std::endl;
    std::cout << "x = [" << x[0] << "]\n";
    std::cout << "f(x)=" << der_free_objective_t::function(x,p) << std::endl;
    std::cout << "Loss: L[f(x)]= " << abs(der_free_objective_t::function(x,p) - 0) << std::endl;
    std::cout << "-----------------------------\n";
}

int main() {
    using T = double;
    // Initialize PAPI
    if (PAPI_library_init(PAPI_VER_CURRENT) != PAPI_VER_CURRENT) {
        std::cerr << "PAPI library initialization error!" << std::endl;
        return 1;
    }

    la::vector_t<T> x(1);
    x << 2.0;

    la::vector_t<T> p(1);
    p << 100;

    // Define optimizers
    gradientdescent_minimizer_t<T> gradient_descent(true, false);
    gradient_descent.set_accuracy(1e-8).set_smfactor(0.5);

    adam_minimizer_t<T> adam(true, false);
    adam.set_params(0.1, 0.9, 0.999, 1e-8).set_accuracy(1e-8).set_smfactor(0.5);

    gradientsampling_minimizer_t<T> gradient_sampling(1e-5, false, 0.5);
    gradient_sampling.set_params(0.9, 0.99, 2.5, 0.6, 0.7);

    neldermead_minimizer_t<T> nelder_mead(1.0, 0.5, 2.0, 1e-8, true);

    // Run benchmarks for custom optimizers
    std::cout << "x = [" << x[0] << "]\n";
    std::cout << "f(x) = " << 100 * x[0] * x[0] << "\n";
    std::cout << "-----------------------------\n";
    run_benchmark("Gradient Descent", gradient_descent, x, p);
    run_benchmark("Adam", adam, x, p);
    run_benchmark("Nelder Mead", nelder_mead, x, p);
    run_benchmark("Gradient Sampling", gradient_sampling, x, p);

    // Using Eigen's NonLinearOptimization
    QuadraticFunctor functor;
    Eigen::NumericalDiff<QuadraticFunctor> numDiff(functor);
    Eigen::LevenbergMarquardt<Eigen::NumericalDiff<QuadraticFunctor>> lm(numDiff);

    Eigen::VectorXd x_eigen(1);
    x_eigen << 2.0;

    auto start = std::chrono::high_resolution_clock::now();
    lm.minimize(x_eigen);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;


    std::cout << "Eigen LNO, Levenberg-Marquardt:\n";
    std::cout << "x = [" << x_eigen[0] << "]\n";
    std::cout << "f(x) = " << x_eigen[0] * x_eigen[0] << std::endl;
    std::cout << "Loss: L[f(x)]= " << abs(der_free_objective_t::function(x_eigen,p) - 0) << std::endl;
    std::cout << "Time elapsed: " << elapsed.count() << " seconds\n";
    std::cout << "-----------------------------\n";

    return 0;
}