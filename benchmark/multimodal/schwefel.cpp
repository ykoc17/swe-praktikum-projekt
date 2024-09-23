#include "benchmark/benchmark_utils.cpp"
#include "apps/schwefel/schwefel.hpp"

// Functor for Schwefel function 
struct SchwefelFunctor {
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
        assert(x.size() == 2);
        int d = x.size();
        double sum = 0;
        for (int i=0; i<d; i++) {
            sum += x[i] * sin(sqrt(abs(x[i])));
        }
        fvec(0) = 418.9829 * d - sum;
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
    int num_test_cases = 10; // You can set this to any number you want
    T range_min = 380.0;
    T range_max = 440.0;

    // Initialize random number generator
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<T> dis(range_min, range_max);

    // Generate random test cases
    std::vector<la::vector_t<T>> test_cases;
    for (int i = 0; i < num_test_cases; ++i) {
        la::vector_t<T> random_point(2);
        random_point(0) = dis(gen);
        random_point(1) = dis(gen);
        test_cases.push_back(random_point);
    }

    la::vector_t<T> p(1);
    p << 100;

    T ground_truth = 0.0;

    // Open files for the average values
    std::vector<std::string> file_names = {
        "average_times_Schwefel.plt",
        "average_iterations_Schwefel.plt",
        "average_losses_Schwefel.plt",
        "ndim_Schwefel_Time_GradientDescent.plt",
        "ndim_Schwefel_Loss_GradientDescent.plt",
        "ndim_Schwefel_Time_Adam.plt",
        "ndim_Schwefel_Loss_Adam.plt",
        "ndim_Schwefel_Time_NelderMead.plt",
        "ndim_Schwefel_Loss_NelderMead.plt",
        "ndim_Schwefel_Time_GradientSampling.plt",
        "ndim_Schwefel_Loss_GradientSampling.plt",
        "ndim_Schwefel_Time_EigenLM.plt",
        "ndim_Schwefel_Loss_EigenLM.plt"
    };

    std::vector<std::unique_ptr<std::ofstream>> ofs;
    for (const auto& file_name : file_names) {
        ofs.push_back(std::make_unique<std::ofstream>(file_name, std::ios::app));
    }


    // Define optimizers
    gradientdescent_minimizer_t<T> gradient_descent(true, false);
    gradient_descent.set_accuracy(1e-4).set_smfactor(0.5);

    //Adaptive smfactor->also test for discontinuous functions
/*     gradientdescent_minimizer_t<T> gradient_descent_as(true, true);
    gradient_descent.set_accuracy(1e-8).set_smfactor(std::numeric_limits<T>::max()); */

    adam_minimizer_t<T> adam(true, false);
    adam.set_params(0.1, 0.9, 0.999, 1e-8).set_accuracy(1e-8).set_smfactor(0.5);

    //Adaptive smfactor->also test for discontinuous functions
/*     adam_minimizer_t<T> adam_as(true, true);
    adam.set_params(0.1, 0.9, 0.999, 1e-8).set_accuracy(1e-8).set_smfactor(std::numeric_limits<T>::max()); */

    gradientsampling_minimizer_t<T> gradient_sampling(0.5, true, 0.5);
    gradient_sampling.set_params(0.8, 0.9, 0.1, 0.6, 0.6);

    neldermead_minimizer_t<T> nelder_mead(1.0, 0.5, 2.0, 1e-8, true);

    // Run benchmarks for custom optimizers
    run_benchmark("GradientDescent", gradient_descent, test_cases, p, ground_truth, ofs, "Schwefel");
    run_benchmark("Adam", adam, test_cases, p, ground_truth, ofs, "Schwefel");
    run_benchmark("NelderMead", nelder_mead, test_cases, p, ground_truth, ofs, "Schwefel");
    run_benchmark("GradientSampling", gradient_sampling, test_cases, p, ground_truth, ofs, "Schwefel");


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Using Eigen's NonLinearOptimization
    SchwefelFunctor functor;
    Eigen::NumericalDiff<SchwefelFunctor> numDiff(functor);
    Eigen::LevenbergMarquardt<Eigen::NumericalDiff<SchwefelFunctor>> lm(numDiff);

    // Run benchmark
    run_benchmark_eigen("EigenLM", lm, test_cases, p, ground_truth, ofs, "Schwefel");
    return 0;
}