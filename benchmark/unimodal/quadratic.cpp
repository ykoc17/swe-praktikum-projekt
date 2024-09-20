#include <iostream>
#include <chrono>
#include <Eigen/Dense>
#include <unsupported/Eigen/NonLinearOptimization>
#include <unsupported/Eigen/NumericalDiff>
#include <papi.h>
#include <random>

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
        fvec(0) = 100 * x(0) * x(0);
        return 0;
    }
};

// Template function to calculate standard deviation
template<typename T, typename U>
T stddev(const std::vector<U>& v, T mean) {
    T sum = 0.0;
    for (auto val : v) {
        sum += (val - mean) * (val - mean);
    }
    return std::sqrt(sum / v.size());
}

template<typename T>
void plot(const std::string& filename, std::vector<T> data)  {
    std::ofstream ofs(filename);
    for (const T& state : data) {
        ofs << state << ' ' << std::endl;
    }
    ofs.close();
}

template<typename Optimizer, typename T>
void run_benchmark(const std::string& opt_name, Optimizer& optimizer, const std::vector<la::vector_t<T>>& test_cases, const la::vector_t<T>& p, const T& ground_truth, std::vector<std::unique_ptr<std::ofstream>>& ofs, const std::string& msg="") {

    std::vector<double> times;
    std::vector<int> iterations;
    std::vector<double> final_values;
    std::vector<long long> flops;
    std::vector<double> losses;


    for (const auto& initial_x : test_cases) {
        la::vector_t<T> x = initial_x;
        int n;
        // Run while measuring time
        auto start = std::chrono::high_resolution_clock::now();
        x=optimizer.run(x,p,n);
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = end - start;

        // Run while measuring Flops
        float real_time_start, proc_time_start, mflops_start;
        long long flops_start;
        if (PAPI_flops(&real_time_start, &proc_time_start, &flops_start, &mflops_start) != PAPI_OK) {
            std::cerr << "PAPI_flops start error!" << std::endl;
        }
        x=optimizer.run(x,p,n);
        float real_time_end, proc_time_end, mflops_end;
        long long flops_end;
        if (PAPI_flops(&real_time_end, &proc_time_end, &flops_end, &mflops_end) != PAPI_OK) {
            std::cerr << "PAPI_flops end error!" << std::endl;
        }
        // Store performance metrics
        times.push_back(elapsed.count());
        iterations.push_back(n);
        final_values.push_back(der_free_objective_t::function(x, p));
        flops.push_back(flops_end - flops_start);
        losses.push_back(abs(der_free_objective_t::function(x,p) - ground_truth));

    }

    // Calculate average standard deviation, max, min, median and quartiles of performance metrics
    auto avg_time = std::accumulate(times.begin(), times.end(), 0.0) / times.size();
    auto avg_iterations = std::accumulate(iterations.begin(), iterations.end(), 0) / iterations.size();
    auto avg_final_value = std::accumulate(final_values.begin(), final_values.end(), 0.0) / final_values.size();
    auto avg_flops = std::accumulate(flops.begin(), flops.end(), 0.0) / flops.size();
    auto avg_loss = std::accumulate(losses.begin(), losses.end(), 0.0) / losses.size();

    // Print steps
    optimizer.plot("steps_Quadratic_" + opt_name + ".plt",0);

    // Print results
    std::cout << opt_name << ":\n";
    if (msg!="") std::cout << msg << std::endl;
    std::cout << "Optimizer ran on " << test_cases.size() << " test cases\n";
    std::cout << "Ground truth: f(x)=" << ground_truth << std::endl;
    std::cout << "-----------------------------\n";

    std::cout << "Average time elapsed: " << avg_time << " seconds.\n";
    plot("time_Quadratic_" + opt_name + ".plt", times);

    std::cout << "Average total FLOPs: " << avg_flops  << "\n";
    plot("flops_Quadratic_" + opt_name + ".plt", flops);

    std::cout << "Average number of iterations: " << avg_iterations  << "\n";
    plot("iterations_Quadratic_" + opt_name + ".plt", iterations);

    std::cout << "Average final value: " << avg_final_value  << "\n";
    plot("final_value_Quadratic_" + opt_name + ".plt", final_values);

    std::cout << "Average Loss: L[f(x)]= " << avg_loss << "\n";
    plot("loss_Quadratic_" + opt_name + ".plt", losses);

    std::cout << "-----------------------------\n";

    *ofs[0] << avg_time << std::endl;
    *ofs[1] << avg_iterations << std::endl;
    *ofs[2] << avg_loss << std::endl;
    *ofs[3] << avg_flops << std::endl;
}

template<typename Optimizer, typename T>
void run_benchmark_eigen(const std::string& opt_name, Optimizer& optimizer, const std::vector<la::vector_t<T>>& test_cases, const la::vector_t<T>& p, const T& ground_truth, std::vector<std::unique_ptr<std::ofstream>>& ofs, const std::string& msg="") {

    std::vector<double> times;
    std::vector<int> iterations;
    std::vector<double> final_values;
    std::vector<long long> flops;
    std::vector<double> losses;


    for (const auto& initial_x : test_cases) {
        la::vector_t<T> x = initial_x;
        int n;

        // Convert la::vector_t to Eigen::VectorXd using Eigen::Map
        Eigen::Map<Eigen::VectorXd> x_map(x.data(), x.size());
        Eigen::VectorXd x_eigen = x_map;

        auto start = std::chrono::high_resolution_clock::now();
        optimizer.minimize(x_eigen); // Ensure this method exists in your optimizer classes
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = end - start;

         // Run while measuring Flops
        float real_time_start, proc_time_start, mflops_start;
        long long flops_start;
        if (PAPI_flops(&real_time_start, &proc_time_start, &flops_start, &mflops_start) != PAPI_OK) {
            std::cerr << "PAPI_flops start error!" << std::endl;
        }
        optimizer.minimize(x_eigen); // Ensure this method exists in your optimizer classes
        float real_time_end, proc_time_end, mflops_end;
        long long flops_end;
        if (PAPI_flops(&real_time_end, &proc_time_end, &flops_end, &mflops_end) != PAPI_OK) {
            std::cerr << "PAPI_flops end error!" << std::endl;
        } 
        std::cout << x_eigen(0) << std::endl;
        //Convert Eigen::VectorXd to la::vector_t
        for (int i = 0; i < x.size(); ++i) {
            x(i) = x_eigen(i);
        }

        // Store performance metrics
        times.push_back(elapsed.count());
        iterations.push_back(n);
        final_values.push_back(der_free_objective_t::function(x, p));
        flops.push_back(flops_end - flops_start);
        losses.push_back(abs(der_free_objective_t::function(x,p) - ground_truth));

    }

    // Calculate average standard deviation, max, min, median and quartiles of performance metrics
    auto avg_time = std::accumulate(times.begin(), times.end(), 0.0) / times.size();
    auto avg_iterations = std::accumulate(iterations.begin(), iterations.end(), 0) / iterations.size();
    auto avg_final_value = std::accumulate(final_values.begin(), final_values.end(), 0.0) / final_values.size();
    auto avg_flops = std::accumulate(flops.begin(), flops.end(), 0.0) / flops.size();
    auto avg_loss = std::accumulate(losses.begin(), losses.end(), 0.0) / losses.size();

    // Print results
    std::cout << opt_name << ":\n";
    if (msg!="") std::cout << msg << std::endl;
    std::cout << "Optimizer ran on " << test_cases.size() << " test cases\n";
    std::cout << "Ground truth: f(x)=" << ground_truth << std::endl;
    std::cout << "-----------------------------\n";

    std::cout << "Average time elapsed: " << avg_time << " seconds.\n";
    plot("time_Quadratic_" + opt_name + ".plt", times);

    std::cout << "Average total FLOPs: " << avg_flops  << "\n";
    plot("flops_Quadratic_" + opt_name + ".plt", flops);

    std::cout << "Average final value: " << avg_final_value  << "\n";
    plot("final_value_Quadratic_" + opt_name + ".plt", final_values);

    std::cout << "Average Loss: L[f(x)]= " << avg_loss << "\n";
    plot("loss_Quadratic_" + opt_name + ".plt", losses);

    std::cout << "-----------------------------\n";

    *ofs[0] << avg_time << std::endl;
    *ofs[1] << avg_iterations << std::endl;
    *ofs[2] << avg_loss << std::endl;
    *ofs[3] << avg_flops << std::endl;
}

int main() {
    using T = double;
    // Initialize PAPI
    if (PAPI_library_init(PAPI_VER_CURRENT) != PAPI_VER_CURRENT) {
        std::cerr << "PAPI library initialization error!" << std::endl;
        return 1;
    }

    // Define the number of test cases and the range
    int num_test_cases = 10; // You can set this to any number you want
    T range_min = -2.0;
    T range_max = 2.0;

    // Initialize random number generator
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<T> dis(range_min, range_max);

    // Generate random test cases
    std::vector<la::vector_t<T>> test_cases;
    for (int i = 0; i < num_test_cases; ++i) {
        la::vector_t<T> random_point(1);
        random_point << dis(gen);
        test_cases.push_back(random_point);
    }

    la::vector_t<T> p(1);
    p << 100;

    T ground_truth = 0.0;

    // Open files for the average values
    std::vector<std::string> file_names = {
        "average_times_Quadratic.plt",
        "average_iterations_Quadratic.plt",
        "average_losses_Quadratic.plt",
        "average_flops_Quadratic.plt"
    };

    std::vector<std::unique_ptr<std::ofstream>> ofs;
    for (const auto& file_name : file_names) {
        ofs.push_back(std::make_unique<std::ofstream>(file_name, std::ios::app));
    }


    // Define optimizers
    gradientdescent_minimizer_t<T> gradient_descent(true, false);
    gradient_descent.set_accuracy(1e-8).set_smfactor(std::numeric_limits<T>::max());

    //Adaptive smfactor->also test for discontinuous functions
/*     gradientdescent_minimizer_t<T> gradient_descent_as(true, true);
    gradient_descent.set_accuracy(1e-8).set_smfactor(std::numeric_limits<T>::max()); */

    adam_minimizer_t<T> adam(true, false);
    adam.set_params(0.1, 0.9, 0.999, 1e-8).set_accuracy(1e-8).set_smfactor(std::numeric_limits<T>::max());

    //Adaptive smfactor->also test for discontinuous functions
/*     adam_minimizer_t<T> adam_as(true, true);
    adam.set_params(0.1, 0.9, 0.999, 1e-8).set_accuracy(1e-8).set_smfactor(std::numeric_limits<T>::max()); */

    gradientsampling_minimizer_t<T> gradient_sampling(1e-8, true, std::numeric_limits<T>::max());
    gradient_sampling.set_params(0.9, 0.99, 2.5, 0.6, 0.7);

    neldermead_minimizer_t<T> nelder_mead(1.0, 0.5, 2.0, 1e-8, true);

    // Run benchmarks for custom optimizers
    run_benchmark("GradientDescent", gradient_descent, test_cases, p, ground_truth, ofs);
    run_benchmark("Adam", adam, test_cases, p, ground_truth, ofs);
    run_benchmark("NelderMead", nelder_mead, test_cases, p, ground_truth, ofs);
    run_benchmark("GradientSampling", gradient_sampling, test_cases, p, ground_truth, ofs);


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Using Eigen's NonLinearOptimization
    QuadraticFunctor functor;
    Eigen::NumericalDiff<QuadraticFunctor> numDiff(functor);
    Eigen::LevenbergMarquardt<Eigen::NumericalDiff<QuadraticFunctor>> lm(numDiff);

    // Run benchmark
    run_benchmark_eigen("EigenLM", lm, test_cases, p, ground_truth, ofs);





    return 0;
}