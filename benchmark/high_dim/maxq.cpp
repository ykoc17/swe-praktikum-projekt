#include "benchmark/benchmark_utils.cpp"
#include "apps/maxq/maxq.hpp"

int main() {
    using T = double;

    int max_dim = 13; // Set

    // Standard test case from the paper
    la::vector_t<T> test_case(max_dim);
    for (int i = 1; i <= max_dim/2 ; ++i) {
        test_case(i-1) = i;
    }
    for (int i = (max_dim/2)+1; i <= max_dim ; ++i) {
        test_case(i-1) = -i;
    }

    //print test case
    std::cout << "Test case vector: " << std::endl;
    for (int i = 0; i < max_dim; ++i) {
        std::cout << test_case(i) << std::endl;
    }

    std::vector<la::vector_t<T>> test_cases = {test_case};

    la::vector_t<T> p(0); // Set

    T ground_truth = 0; // Set

    // Open files for the average values
    std::vector<std::string> file_names = { // Set
        "average_times_Maxq.plt",
        "average_iterations_Maxq.plt",
        "average_losses_Maxq.plt",
        "ndim_Maxq_Time_GradientDescent.plt",
        "ndim_Maxq_Loss_GradientDescent.plt",
        "ndim_Maxq_Time_Adam.plt",
        "ndim_Maxq_Loss_Adam.plt",
        "ndim_Maxq_Time_NelderMead.plt",
        "ndim_Maxq_Loss_NelderMead.plt",
        "ndim_Maxq_Time_GradientSampling.plt",
        "ndim_Maxq_Loss_GradientSampling.plt"
    };

    std::vector<std::unique_ptr<std::ofstream>> ofs;
    for (const auto& file_name : file_names) {
        ofs.push_back(std::make_unique<std::ofstream>(file_name, std::ios::app));
    }


    // Define optimizers
    gradientdescent_minimizer_t<T> gradient_descent(true, false);
    gradient_descent.set_accuracy(1e-7).set_smfactor(0.1);

    //Adaptive smfactor->also test for discontinuous functions
/*     gradientdescent_minimizer_t<T> gradient_descent_as(true, true);
    gradient_descent.set_accuracy(1e-8).set_smfactor(std::numeric_limits<T>::max()); */

    adam_minimizer_t<T> adam(true, false);
    adam.set_params(0.1, 0.9, 0.999, 1e-8).set_accuracy(1e-7).set_smfactor(0.1);

    //Adaptive smfactor->also test for discontinuous functions
/*     adam_minimizer_t<T> adam_as(true, true);
    adam.set_params(0.1, 0.9, 0.999, 1e-8).set_accuracy(1e-8).set_smfactor(std::numeric_limits<T>::max()); */

    gradientsampling_minimizer_t<T> gradient_sampling(1e-7, true, 5);
    gradient_sampling.set_params(0.9, 0.99, 2.5, 0.6, 0.7);

    neldermead_minimizer_t<T> nelder_mead(1.0, 0.5, 2.0, 1e-7, true);

    // Set
    // Run benchmarks for custom optimizers
    std::cout << "Running benchmarks for custom optimizers...\n";
    //run_benchmark("GradientDescent", gradient_descent, test_cases, p, ground_truth, ofs, "Maxq");
    run_benchmark("Adam", adam, test_cases, p, ground_truth, ofs, "Maxq");
    run_benchmark("NelderMead", nelder_mead, test_cases, p, ground_truth, ofs, "Maxq");
    //run_benchmark("GradientSampling", gradient_sampling, test_cases, p, ground_truth, ofs, "Maxq");

    return 0;
}