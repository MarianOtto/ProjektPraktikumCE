#pragma once
#include <cmath>

namespace SimpleTauFinder {
    float determine_tau(float* samples, float* times, int size);
}

namespace AdvancedTauFinder {
    float determine_tau(float* samples, float* times, int size);
    void test_householder();
}