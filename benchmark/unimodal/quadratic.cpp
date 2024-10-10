#include "benchmark/benchmark_utils.cpp"
#include "apps/quadratic/quadratic.hpp"


// Functor for 1D Quadratic function x*x
/* struct QuadraticFunctor {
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
}; */


int main() {
    using T = double;
/*     // Initialize PAPI
    if (PAPI_library_init(PAPI_VER_CURRENT) != PAPI_VER_CURRENT) {
        std::cerr << "PAPI library initialization error!" << std::endl;
        return 1;
    } */

    // Define the number of test cases and the range
    int num_test_cases = 10; // You can set this to any number you want
    T range_min = -100.0;
    T range_max = 100.0;

    // Calculate step size
    T step_size = (range_max - range_min) / (num_test_cases - 1);

    // Generate linspace test cases
    std::vector<la::vector_t<T>> test_cases;
    for (int i = 0; i < num_test_cases; ++i) {
        la::vector_t<T> point(1); // Set
        point(0) = range_min + i * step_size; // Set
        test_cases.push_back(point);
    }

    // Print the test cases for verification
    std::cout << "Test cases: " << std::endl;
    for (const auto& point : test_cases) {
        std::cout << point(0) << std::endl;
    }

    la::vector_t<T> p(1);
    p << 100;

    T ground_truth = 0.0;

    // Open files for the average values
    std::vector<std::string> file_names = {
        "average_times_Quadratic.plt",
        "average_iterations_Quadratic.plt",
        "average_losses_Quadratic.plt",
        "ndim_Quadratic_Time_GradientDescent.plt",
        "ndim_Quadratic_Loss_GradientDescent.plt",
        "ndim_Quadratic_Time_Adam.plt",
        "ndim_Quadratic_Loss_Adam.plt",
        "ndim_Quadratic_Time_NelderMead.plt",
        "ndim_Quadratic_Loss_NelderMead.plt",
        "ndim_Quadratic_Time_GradientSampling.plt",
        "ndim_Quadratic_Loss_GradientSampling.plt",
        "ndim_Quadratic_Time_EigenLM.plt",
        "ndim_Quadratic_Loss_EigenLM.plt"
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
    run_benchmark("GradientDescent", gradient_descent, test_cases, p, ground_truth, ofs, "Quadratic");
    run_benchmark("Adam", adam, test_cases, p, ground_truth, ofs, "Quadratic");
    run_benchmark("NelderMead", nelder_mead, test_cases, p, ground_truth, ofs, "Quadratic");
    run_benchmark("GradientSampling", gradient_sampling, test_cases, p, ground_truth, ofs, "Quadratic");


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*     // Using Eigen's NonLinearOptimization
    QuadraticFunctor functor;
    Eigen::NumericalDiff<QuadraticFunctor> numDiff(functor);
    Eigen::LevenbergMarquardt<Eigen::NumericalDiff<QuadraticFunctor>> lm(numDiff);

    lm.parameters.ftol = 1e-8; // Function tolerance
    lm.parameters.xtol = 1e-8; // Parameter tolerance

    // Run benchmark
    run_benchmark_eigen("EigenLM", lm, test_cases, p, ground_truth, ofs, "Quadratic"); */





    return 0;
}