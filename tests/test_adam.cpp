#include <gtest/gtest.h>
#include "src/adam.hpp"
#include "src/linearAlgebra.hpp"
#include "src/derivativeObjective.hpp"
#include <cassert>
#include <cmath>

template<typename T> 
void der_objective_t<T>::f(const la::vector_t<SType<T>> &x, SOutType &y, const la::vector_t<T> &p) { 
  using namespace std;
  int n=x.size(); assert(n>1); assert(p.size()==n);
  y=((p(0)*(sin(p(0))+x(0)))*(p(0)*(sin(p(0))+x(0)))) + ((p(1)*(sin(p(1))+x(1)))*(p(1)*(sin(p(1))+x(1))));
}

// Basic Functionality Test
TEST(AdamMinimizerTest, BasicFunctionality) {
    using T = double;
    la::vector_t<T> x(2);
    la::vector_t<T> p(2);
    x << 1.0, 2.0;
    p << 3.0, 4.0;
    T expected_x0 = -sin(p(0));
    T expected_x1 = -sin(p(1));

    adam_minimizer_t<T> minimizer(1e-7, true);
    minimizer.set_params(0.001, 0.9, 0.999, 1e-8);
    la::vector_t<T> result = minimizer.run(x, p);

    // Replace expected_result with the actual expected result
    la::vector_t<T> expected_result(2);
    expected_result << expected_x0, expected_x1;

    EXPECT_TRUE(result.isApprox(expected_result, 1e-6));
}

// Boundary Conditions Test
TEST(AdamMinimizerTest, BoundaryConditions) {
    using T = double;
    la::vector_t<T> x(2);
    la::vector_t<T> p(2);
    x << 1e-10, 1e10;
    p << 1e-10, 1e10;
    T expected_x0 = -sin(p(0));
    T expected_x1 = -sin(p(1));

    adam_minimizer_t<T> minimizer(1e-7, true);
    minimizer.set_params(0.001, 0.9, 0.999, 1e-8);
    la::vector_t<T> result = minimizer.run(x, p);

    // Replace expected_result with the actual expected result
    la::vector_t<T> expected_result(2);
    expected_result << expected_x0, expected_x1;

    EXPECT_TRUE(result.isApprox(expected_result, 1e-6));
}

// Edge Cases Test
TEST(AdamMinimizerTest, EdgeCases) {
    using T = double;
    la::vector_t<T> x(1);
    la::vector_t<T> p(1);
    x << 1.0;
    p << 2.0;
    T expected_x0 = -sin(p(0));

    adam_minimizer_t<T> minimizer(1e-7, true);
    minimizer.set_params(0.001, 0.9, 0.999, 1e-8);
    la::vector_t<T> result = minimizer.run(x, p);

    // Replace expected_result with the actual expected result
    la::vector_t<T> expected_result(1);
    expected_result << expected_x0;

    EXPECT_TRUE(result.isApprox(expected_result, 1e-6));
}

// Performance Test
TEST(AdamMinimizerTest, Performance) {
    using T = double;
    int size = 1000000;
    la::vector_t<T> x(size);
    la::vector_t<T> p(size);
    for (int i = 0; i < size; ++i) {
        x[i] = static_cast<T>(i);
        p[i] = static_cast<T>(i + 1);
    }

    adam_minimizer_t<T> minimizer(1e-7, true);
    minimizer.set_params(0.001, 0.9, 0.999, 1e-8);
    la::vector_t<T> result = minimizer.run(x, p);

    // Replace expected_result with the actual expected result
    la::vector_t<T> expected_result(size);
    for (int i = 0; i < size; ++i) {
        expected_result[i] = -sin(p(i));
    }

    EXPECT_TRUE(result.isApprox(expected_result, 1e-6));
}

// Exception Handling Test
TEST(AdamMinimizerTest, ExceptionHandling) {
    using T = double;
    la::vector_t<T> x(2);
    la::vector_t<T> p(3); // Different size to trigger an error
    x << 1.0, 2.0;
    p << 3.0, 4.0, 5.0;

    adam_minimizer_t<T> minimizer(1e-7, true);
    minimizer.set_params(0.001, 0.9, 0.999, 1e-8);

    EXPECT_THROW({
        minimizer.run(x, p);
    }, std::invalid_argument);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}