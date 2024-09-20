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
        fvec(0) = x(0) * x(0);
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
void run_benchmark(const std::string& opt_name, Optimizer& optimizer, const std::vector<la::vector_t<T>>& test_cases, const la::vector_t<T>& p, const T& ground_truth, const std::string& msg="") {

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

    auto stddev_time = stddev(times, avg_time);
    auto stddev_iterations = stddev(std::vector<double>(iterations.begin(), iterations.end()), avg_iterations);
    auto stddev_final_value = stddev(final_values, avg_final_value);
    auto stddev_flops = stddev(flops, avg_flops);
    auto stddev_loss = stddev(losses, avg_loss);

    auto max_time = *std::max_element(times.begin(), times.end());
    auto max_iterations = *std::max_element(iterations.begin(), iterations.end());
    auto max_final_value = *std::max_element(final_values.begin(), final_values.end());
    auto max_flops = *std::max_element(flops.begin(), flops.end());
    auto max_loss = *std::max_element(losses.begin(), losses.end());

    auto min_time = *std::min_element(times.begin(), times.end());
    auto min_iterations = *std::min_element(iterations.begin(), iterations.end());
    auto min_final_value = *std::min_element(final_values.begin(), final_values.end());
    auto min_flops = *std::min_element(flops.begin(), flops.end());
    auto min_loss = *std::min_element(losses.begin(), losses.end());

    std::sort(times.begin(), times.end());
    std::sort(iterations.begin(), iterations.end());
    std::sort(final_values.begin(), final_values.end());
    std::sort(flops.begin(), flops.end());
    std::sort(losses.begin(), losses.end());

    auto median_time = times[times.size() / 2];
    auto median_iterations = iterations[iterations.size() / 2];
    auto median_final_value = final_values[final_values.size() / 2];
    auto median_flops = flops[flops.size() / 2];
    auto median_loss = losses[losses.size() / 2];

    auto first_quartile_time = times[times.size() / 4];
    auto first_quartile_iterations = iterations[iterations.size() / 4];
    auto first_quartile_final_value = final_values[final_values.size() / 4];
    auto first_quartile_flops = flops[flops.size() / 4];
    auto first_quartile_loss = losses[losses.size() / 4];

    auto third_quartile_time = times[3 * times.size() / 4];
    auto third_quartile_iterations = iterations[3 * iterations.size() / 4];
    auto third_quartile_final_value = final_values[3 * final_values.size() / 4];
    auto third_quartile_flops = flops[3 * flops.size() / 4];
    auto third_quartile_loss = losses[3 * losses.size() / 4];

    // Print steps
    optimizer.plot("steps_Quadratic_" + opt_name + ".plt",0);

    // Print results
    std::cout << opt_name << ":\n";
    if (msg!="") std::cout << msg << std::endl;
    std::cout << "Optimizer ran on " << test_cases.size() << " test cases\n";
    std::cout << "Ground truth: f(x)=" << ground_truth << std::endl;
    std::cout << "-----------------------------\n";
    std::cout << "Average time elapsed: " << avg_time << " seconds (stddev: " << stddev_time << ")\n";
/*     std::cout << "Max time elapsed: " << max_time << " seconds\n";
    std::cout << "Min time elapsed: " << min_time << " seconds\n";
    std::cout << "Median time elapsed: " << median_time << " seconds\n";
    std::cout << "First quartile time elapsed: " << first_quartile_time << " seconds\n";
    std::cout << "Third quartile time elapsed: " << third_quartile_time << " seconds\n"; */
    plot("time_Quadratic_" + opt_name + ".plt", times);
    std::cout << "\n";

    std::cout << "Average total FLOPs: " << avg_flops << " (stddev: " << stddev_flops << ")\n";
/*     std::cout << "Max total FLOPs: " << max_flops << "\n";
    std::cout << "Min total FLOPs: " << min_flops << "\n";
    std::cout << "Median total FLOPs: " << median_flops << "\n";
    std::cout << "First quartile total FLOPs: " << first_quartile_flops << "\n";
    std::cout << "Third quartile total FLOPs: " << third_quartile_flops << "\n"; */
    plot("flops_Quadratic_" + opt_name + ".plt", flops);
    std::cout << "\n";

    std::cout << "Average number of iterations: " << avg_iterations << " (stddev: " << stddev_iterations << ")\n";
/*     std::cout << "Max number of iterations: " << max_iterations << "\n";
    std::cout << "Min number of iterations: " << min_iterations << "\n";
    std::cout << "Median number of iterations: " << median_iterations << "\n";
    std::cout << "First quartile number of iterations: " << first_quartile_iterations << "\n";
    std::cout << "Third quartile number of iterations: " << third_quartile_iterations << "\n"; */
    plot("iterations_Quadratic_" + opt_name + ".plt", iterations);
    std::cout << "\n";

    std::cout << "Average final value: " << avg_final_value << " (stddev: " << stddev_final_value << ")\n";
/*     std::cout << "Max final value: " << max_final_value << "\n";
    std::cout << "Min final value: " << min_final_value << "\n";
    std::cout << "Median final value: " << median_final_value << "\n";
    std::cout << "First quartile final value: " << first_quartile_final_value << "\n";
    std::cout << "Third quartile final value: " << third_quartile_final_value << "\n"; */
    plot("final_value_Quadratic_" + opt_name + ".plt", final_values);
    std::cout << "\n";

    std::cout << "Average Loss: L[f(x)]= " << avg_loss << " (stddev: " << stddev_loss << ")\n";
/*     std::cout << "Max Loss: L[f(x)]= " << max_loss << "\n";
    std::cout << "Min Loss: L[f(x)]= " << min_loss << "\n";
    std::cout << "Median Loss: L[f(x)]= " << median_loss << "\n";
    std::cout << "First quartile Loss: L[f(x)]= " << first_quartile_loss << "\n";
    std::cout << "Third quartile Loss: L[f(x)]= " << third_quartile_loss << "\n"; */
    plot("loss_Quadratic_" + opt_name + ".plt", losses);
    std::cout << "\n";

    std::cout << "-----------------------------\n";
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

    // Define optimizers
    gradientdescent_minimizer_t<T> gradient_descent(true, false);
    gradient_descent.set_accuracy(1e-8).set_smfactor(0.5);

    adam_minimizer_t<T> adam(true, false);
    adam.set_params(0.1, 0.9, 0.999, 1e-8).set_accuracy(1e-8).set_smfactor(0.5);

    gradientsampling_minimizer_t<T> gradient_sampling(1e-5, false, 0.5);
    gradient_sampling.set_params(0.9, 0.99, 2.5, 0.6, 0.7);

    neldermead_minimizer_t<T> nelder_mead(1.0, 0.5, 2.0, 1e-8, true);

    // Run benchmarks for custom optimizers
    run_benchmark("GradientDescent", gradient_descent, test_cases, p, ground_truth);
    run_benchmark("Adam", adam, test_cases, p, ground_truth);
    run_benchmark("NelderMead", nelder_mead, test_cases, p, ground_truth);
    run_benchmark("GradientSampling", gradient_sampling, test_cases, p, ground_truth);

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

    Eigen::VectorXd x_eigen1(1);
    x_eigen1 << 2.0;

    // Start counting FLOPs
    float real_time_start, proc_time_start, mflops_start;
    long long flops_start;
    if (PAPI_flops(&real_time_start, &proc_time_start, &flops_start, &mflops_start) != PAPI_OK) {
        std::cerr << "PAPI_flops start error!" << std::endl;
    }
    lm.minimize(x_eigen1);
    // Stop counting FLOPs
    float real_time_end, proc_time_end, mflops_end;
    long long flops_end;
    if (PAPI_flops(&real_time_end, &proc_time_end, &flops_end, &mflops_end) != PAPI_OK) {
        std::cerr << "PAPI_flops end error!" << std::endl;
    }


    std::cout << "Eigen LNO, Levenberg-Marquardt:\n";
    std::cout << "x = [" << x_eigen[0] << "]\n";
    std::cout << "f(x) = " << x_eigen[0] * x_eigen[0] << std::endl;
    std::cout << "Loss: L[f(x)]= " << abs(der_free_objective_t::function(x_eigen,p) - ground_truth) << std::endl;
    std::cout << "Time elapsed: " << elapsed.count() << " seconds\n";
    std::cout << "-----------------------------\n";

    return 0;
}