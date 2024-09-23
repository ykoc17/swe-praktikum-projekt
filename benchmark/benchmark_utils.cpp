#pragma once

#include <iostream>
#include <chrono>
#include <Eigen/Dense>
#include <unsupported/Eigen/NonLinearOptimization>
#include <unsupported/Eigen/NumericalDiff>
#include <papi.h>
#include <random>
#include <string>

#include "src/gradientDescent.hpp"
#include "src/adam.hpp"
#include "src/nelderMead.hpp"
#include "src/gradientSampling.hpp"
#include "src/linearAlgebra.hpp"

template<typename T>
void plot(const std::string& filename, std::vector<T> data)  {
    std::ofstream ofs(filename);
    for (const T& state : data) {
        ofs << state << ' ' << std::endl;
    }
    ofs.close();
}

template<typename Optimizer, typename T>
void run_benchmark(const std::string& opt_name, Optimizer& optimizer, const std::vector<la::vector_t<T>>& test_cases, const la::vector_t<T>& p, const T& ground_truth, std::vector<std::unique_ptr<std::ofstream>>& ofs, const std::string& system_name) {
    std::cout << "Running benchmarks for " << opt_name << "...\n";
    std::vector<double> times;
    std::vector<int> iterations;
    std::vector<double> final_values;
    std::vector<long long> flops;
    std::vector<double> losses;


    for (const auto& initial_x : test_cases) {
/*         std::cout << "x0=" << initial_x(0) << std::endl;
        if (test_cases[0].size()==2) std::cout << "x1=" << initial_x(1) << std::endl; */
        la::vector_t<T> x = initial_x;
        int n;
        // Run while measuring time
        auto start = std::chrono::high_resolution_clock::now();
        x=optimizer.run(x,p,n);
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = end - start;
            // Print steps
        if (test_cases[0].size()==1) 
        {
            optimizer.plot("steps_"+ std::to_string(initial_x(0)) + "_" + system_name +"_" + opt_name + ".plt",0);
        }
        if (test_cases[0].size()==2) 
        {
            optimizer.plot("steps_"+ std::to_string(initial_x(0)) + "_"+ std::to_string(initial_x(1))+ "_" + system_name +"_" + opt_name + ".plt",0,1);
        }

/*         // Run while measuring Flops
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
        } */

        // Store performance metrics
        times.push_back(elapsed.count());
        iterations.push_back(n);
        final_values.push_back(der_free_objective_t::function(x, p));
        //flops.push_back(flops_end - flops_start);
        losses.push_back(abs(der_free_objective_t::function(x,p) - ground_truth));

    }

    // Calculate average standard deviation, max, min, median and quartiles of performance metrics
    auto avg_time = std::accumulate(times.begin(), times.end(), 0.0) / times.size();
    auto avg_iterations = std::accumulate(iterations.begin(), iterations.end(), 0) / iterations.size();
    auto avg_final_value = std::accumulate(final_values.begin(), final_values.end(), 0.0) / final_values.size();
    //auto avg_flops = std::accumulate(flops.begin(), flops.end(), 0.0) / flops.size();
    auto avg_loss = std::accumulate(losses.begin(), losses.end(), 0.0) / losses.size();

    // Print results
    std::cout << opt_name << ":\n";
    std::cout << "Optimizer ran on " << test_cases.size() << " test cases\n";
    std::cout << "Ground truth: f(x)=" << ground_truth << std::endl;
    std::cout << "-----------------------------\n";

    std::cout << "Average time elapsed: " << avg_time << " seconds.\n";
    plot("time_"+ system_name +"_" + opt_name + ".plt", times);

/*     std::cout << "Average total FLOPs: " << avg_flops  << "\n";
    plot("flops_"+ system_name +"_" + opt_name + ".plt", flops); */

    std::cout << "Average number of iterations: " << avg_iterations  << "\n";
    plot("iterations_"+ system_name +"_" + opt_name + ".plt", iterations);

    std::cout << "Average final value: " << avg_final_value  << "\n";
    plot("final_value_"+ system_name +"_" + opt_name + ".plt", final_values);

    std::cout << "Average Loss: L[f(x)]= " << avg_loss << "\n";
    plot("loss_"+ system_name +"_" + opt_name + ".plt", losses);

    std::cout << "-----------------------------\n";

    *ofs[0] << avg_time << std::endl;
    *ofs[1] << avg_iterations << std::endl;
    *ofs[2] << avg_loss << std::endl;
    //*ofs[3] << avg_flops << std::endl;
    if (opt_name == "GradientDescent") {
        *ofs[3] << avg_time << std::endl;
        *ofs[4] << avg_loss << std::endl;
    }
    if (opt_name == "Adam") {
        *ofs[5] << avg_time << std::endl;
        *ofs[6] << avg_loss << std::endl;
    }
    if (opt_name == "NelderMead") {
        *ofs[7] << avg_time << std::endl;
        *ofs[8] << avg_loss << std::endl;
    }
    if (opt_name == "GradientSampling") {
        *ofs[9] << avg_time << std::endl;
        *ofs[10] << avg_loss << std::endl;
    }
}

template<typename Optimizer, typename T>
void run_benchmark_eigen(const std::string& opt_name, Optimizer& optimizer, const std::vector<la::vector_t<T>>& test_cases, const la::vector_t<T>& p, const T& ground_truth, std::vector<std::unique_ptr<std::ofstream>>& ofs, const std::string& system_name) {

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
        int status = optimizer.minimize(x_eigen);
        //std::cout << "Optimization status: " << status << std::endl;
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = end - start;

/*          // Run while measuring Flops
        float real_time_start, proc_time_start, mflops_start;
        long long flops_start;
        if (PAPI_flops(&real_time_start, &proc_time_start, &flops_start, &mflops_start) != PAPI_OK) {
            std::cerr << "PAPI_flops start error!" << std::endl;
        }
        optimizer.minimize(x_eigen);
        float real_time_end, proc_time_end, mflops_end;
        long long flops_end;
        if (PAPI_flops(&real_time_end, &proc_time_end, &flops_end, &mflops_end) != PAPI_OK) {
            std::cerr << "PAPI_flops end error!" << std::endl;
        } */ 

        //Convert Eigen::VectorXd to la::vector_t
        for (int i = 0; i < x.size(); ++i) {
            x(i) = x_eigen(i);
        }

        // Store performance metrics
        times.push_back(elapsed.count());
        iterations.push_back(n);
        final_values.push_back(der_free_objective_t::function(x, p));
        //flops.push_back(flops_end - flops_start);
        losses.push_back(abs(der_free_objective_t::function(x,p) - ground_truth));

    }

    // Calculate average standard deviation, max, min, median and quartiles of performance metrics
    auto avg_time = std::accumulate(times.begin(), times.end(), 0.0) / times.size();
    auto avg_iterations = std::accumulate(iterations.begin(), iterations.end(), 0) / iterations.size();
    auto avg_final_value = std::accumulate(final_values.begin(), final_values.end(), 0.0) / final_values.size();
    //auto avg_flops = std::accumulate(flops.begin(), flops.end(), 0.0) / flops.size();
    auto avg_loss = std::accumulate(losses.begin(), losses.end(), 0.0) / losses.size();

    // Print results
    std::cout << opt_name << ":\n";
    std::cout << "Optimizer ran on " << test_cases.size() << " test cases\n";
    std::cout << "Ground truth: f(x)=" << ground_truth << std::endl;
    std::cout << "-----------------------------\n";

    std::cout << "Average time elapsed: " << avg_time << " seconds.\n";
    plot("time_"+ system_name +"_" + opt_name + ".plt", times);

/*     std::cout << "Average total FLOPs: " << avg_flops  << "\n";
    plot("flops_"+ system_name +"_" + opt_name + ".plt", flops); */

    std::cout << "Average final value: " << avg_final_value  << "\n";
    plot("final_value_"+ system_name +"_" + opt_name + ".plt", final_values);

    std::cout << "Average Loss: L[f(x)]= " << avg_loss << "\n";
    plot("loss_"+ system_name +"_" + opt_name + ".plt", losses);

    std::cout << "-----------------------------\n";

    *ofs[0] << avg_time << std::endl;
    *ofs[1] << avg_iterations << std::endl;
    *ofs[2] << avg_loss << std::endl;
    //*ofs[3] << avg_flops << std::endl;
}

