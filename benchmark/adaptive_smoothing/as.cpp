#include "benchmark/benchmark_utils.cpp"
#include "apps/dem/dem.hpp"
#include <thread>
#include <chrono>

// Functor for 2D Dem function


int main() {
    using T = double;

    // Define the number of test cases and the range
    int num_test_cases = 1; // Set
    T range_min = -20.0;
    T range_max = 20.0;
    //40x40 box around origin

/*     // Initialize random number generator
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<T> dis(range_min, range_max);

    // Generate random test cases
    std::vector<la::vector_t<T>> test_cases;
    for (int i = 0; i < num_test_cases; ++i) {
        la::vector_t<T> random_point(2); // Set
        random_point(0) = dis(gen); // Set
        random_point(1) = dis(gen); // Set
        test_cases.push_back(random_point);
    } */

    std::vector<la::vector_t<T>> test_cases;
    la::vector_t<T> test_case2(2);
    test_case2(0)=1.0;
    test_case2(1)=1.0;
    test_cases.push_back(test_case2);

    la::vector_t<T> p(0); // Set

    T ground_truth = -3; // Set

    // Open files for the average values
    std::vector<std::string> file_names = {
        "average_times_Dem.plt",
        "average_iterations_Dem.plt",
        "average_losses_Dem.plt",
        "ndim_Dem_Time_GradientDescent.plt",
        "ndim_Dem_Loss_GradientDescent.plt",
        "ndim_Dem_Time_Adam.plt",
        "ndim_Dem_Loss_Adam.plt",
        "ndim_Dem_Time_NelderMead.plt",
        "ndim_Dem_Loss_NelderMead.plt",
        "ndim_Dem_Time_GradientSampling.plt",
        "ndim_Dem_Loss_GradientSampling.plt",
        "ndim_Dem_Time_EigenLM.plt",
        "ndim_Dem_Loss_EigenLM.plt"
    };

    std::vector<std::unique_ptr<std::ofstream>> ofs;
    for (const auto& file_name : file_names) {
        ofs.push_back(std::make_unique<std::ofstream>(file_name, std::ios::app));
    }


    // Smoothing on but no adaptive smfactor
    gradientdescent_minimizer_t<T> gradient_descent_asoff_son(true, false);
    gradient_descent_asoff_son.set_accuracy(1e-8).set_smfactor(0.5);
    adam_minimizer_t<T> adam_asoff_son(true, false);
    adam_asoff_son.set_params(0.1, 0.9, 0.999, 1e-8).set_accuracy(1e-8).set_smfactor(0.5);

    // Adaptive smfactor
    gradientdescent_minimizer_t<T> gradient_descent_ason_son(true, true);
    gradient_descent_ason_son.set_accuracy(1e-8).set_smfactor(0.5).set_sm_upper_bound(10).set_sm_lower_bound(1e-8).set_sm_update_factor(0.1);
    adam_minimizer_t<T> adam_ason_son(true, true);
    adam_ason_son.set_params(0.1, 0.9, 0.999, 1e-8).set_accuracy(1e-8).set_smfactor(0.5);

    // Set
    // Run benchmarks for custom optimizers

    run_benchmark("GradientDescent_asoff_son", gradient_descent_asoff_son, test_cases, p, ground_truth, ofs, "Dem");
    run_benchmark("Adam_asoff_son", adam_asoff_son, test_cases, p, ground_truth, ofs, "Dem");
    run_benchmark("GradientDescent_ason_son", gradient_descent_ason_son, test_cases, p, ground_truth, ofs, "Dem");
    run_benchmark("Adam_ason_son", adam_ason_son, test_cases, p, ground_truth, ofs, "Dem");


    return 0;
}