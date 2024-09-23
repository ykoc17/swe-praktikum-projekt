#include "benchmark/benchmark_utils.cpp"
#include "apps/dem/dem.hpp"

// Functor for 2D Dem function
struct DemFunctor { // Set
    // Required typedefs and constants
    typedef double Scalar;
    typedef Eigen::VectorXd InputType;
    typedef Eigen::VectorXd ValueType;
    typedef Eigen::MatrixXd JacobianType;

    enum {
        InputsAtCompileTime = 2,
        ValuesAtCompileTime = 1
    };

    // Number of inputs
    int inputs() const { return 2; }
    // Number of values
    int values() const { return 1; }

    // Operator to compute the function value
    int operator()(const Eigen::VectorXd &x, Eigen::VectorXd &fvec) const {
        assert(x.size() == 2);
        if (5*x(0) + x(1) > -5*x(0) + x(1)) {
            if (5*x(0) + x(1) > x(0)*x(0) + x(1)*x(1) + 4*x(1)) {
                fvec(0) = 5*x(0) + x(1);
            } else {
                fvec(0) = x(0)*x(0) + x(1)*x(1) + 4*x(1);
            }
        } else {
            if (-5*x(0) + x(1) > x(0)*x(0) + x(1)*x(1) + 4*x(1)) {
                fvec(0) = -5*x(0) + x(1);
            } else {
                fvec(0) = x(0)*x(0) + x(1)*x(1) + 4*x(1);
            }
        }
        return 0;
    }
};


int main() {
    using T = double;
    // Initialize PAPI
    if (PAPI_library_init(PAPI_VER_CURRENT) != PAPI_VER_CURRENT) {
        std::cerr << "PAPI library initialization error!" << std::endl;
        return 1;
    }

    // Define the number of test cases and the range
    int num_test_cases = 100; // Set
    T range_min = -100.0;
    T range_max = 100.0;
    //40x40 box around origin

    // Initialize random number generator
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
    }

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


    // Define optimizers
    gradientdescent_minimizer_t<T> gradient_descent(true, false);
    gradient_descent.set_accuracy(1e-8).set_smfactor(0.5);

    //Adaptive smfactor->also test for discontinuous functions
/*     gradientdescent_minimizer_t<T> gradient_descent_as(true, true);
    gradient_descent.set_accuracy(1e-8).set_smfactor(std::numeric_limits<T>::max()); */

    adam_minimizer_t<T> adam(true, false);
    adam.set_params(0.1, 0.9, 0.999, 1e-8).set_accuracy(1e-8).set_smfactor(0.5);

    //Adaptive smfactor->also test for discontinuous functions
/*     adam_minimizer_t<T> adam_as(true, true);
    adam.set_params(0.1, 0.9, 0.999, 1e-8).set_accuracy(1e-8).set_smfactor(std::numeric_limits<T>::max()); */

    gradientsampling_minimizer_t<T> gradient_sampling(1e-8, true, 0.5);
    gradient_sampling.set_params(0.9, 0.99, 2.5, 0.6, 0.7);

    neldermead_minimizer_t<T> nelder_mead(1.0, 0.5, 2.0, 1e-8, true);

    // Set
    // Run benchmarks for custom optimizers
    run_benchmark("GradientDescent", gradient_descent, test_cases, p, ground_truth, ofs, "Dem");
    run_benchmark("Adam", adam, test_cases, p, ground_truth, ofs, "Dem");
    run_benchmark("NelderMead", nelder_mead, test_cases, p, ground_truth, ofs, "Dem");
    run_benchmark("GradientSampling", gradient_sampling, test_cases, p, ground_truth, ofs, "Dem");


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Using Eigen's NonLinearOptimization
    DemFunctor functor;
    Eigen::NumericalDiff<DemFunctor> numDiff(functor);
    Eigen::LevenbergMarquardt<Eigen::NumericalDiff<DemFunctor>> lm(numDiff);

    lm.parameters.ftol = 1e-8; // Function tolerance
    lm.parameters.xtol = 1e-8; // Parameter tolerance

    // Run benchmark
    run_benchmark_eigen("EigenLM", lm, test_cases, p, ground_truth, ofs, "Dem"); // Set





    return 0;
}