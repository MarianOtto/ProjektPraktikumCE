#pragma once
#include <cmath>


namespace SimpleTauFinder {
    inline float rc_response(float t, float tau) {
        if (t < 0.f) {
            return 0.f;
        } else {
            return 1 - std::exp(-t/tau);
        }
    }

    inline float rc_response_dtau(float t, float tau) {
        if (t < 0.f) {
            return 0.f;
        } else {
            return  -(t*std::exp(-t/tau))/(tau*tau);
        }
    }
}

namespace AdvancedTauFinder {
    inline float rc_response(float t, float tau, float t_0) {
        if (t < t_0) {
            return 0.f;
        } else {
            return 1 - std::exp(-(t - t_0)/tau);
        }
    }

    inline float rc_response_dtau(float t, float tau, float t_0) {
        if (t < t_0) {
            return 0.f;
        } else {
            return -((t - t_0)*std::exp(-(t - t_0)/tau))/(tau*tau);
        }
    }

    inline float rc_response_dt0(float t, float tau, float t_0) {
        if (t < t_0) {
            return 0.f;
        } else {
            return -(1/tau)*std::exp(-(t - t_0) / tau);
        }
    }
}