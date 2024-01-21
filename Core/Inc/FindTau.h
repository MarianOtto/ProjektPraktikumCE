#pragma once
#include <cmath>
#include "ArrayDatastructures.h"
namespace SimpleTauFinder {
    float determine_tau(float* samples, float* times, int size);
}

namespace AdvancedTauFinder {
    float determine_tau(LazyFloatCastAndScale values, LazyGenerateTime times, int size);
    void test_householder();
}
