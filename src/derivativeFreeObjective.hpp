#pragma once

#include "linearAlgebra.hpp"


struct der_free_objective_t {
    template <typename T>
    static T function(const la::vector_t<T>& x, const la::vector_t<T>& p);
};
