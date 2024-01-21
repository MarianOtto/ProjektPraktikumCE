#pragma once

#include <concepts>
#include "ResponseFunctions.h"
#include "stdint.h"

template <typename T>
concept FloatArray = requires(T t, std::size_t s) {
    { t[s] } -> std::convertible_to<float>;
};

class LazyFloatCastAndScale {
private:
	uint16_t* arr;
public:
	LazyFloatCastAndScale(uint16_t* arr): arr(arr) {}
	inline float operator[] (std::size_t index) {
		return static_cast<float>(arr[index]) / 4095.f;
	}
};
class LazyGenerateTime {
private:
	float intervall;
public:
	LazyGenerateTime(float intervall): intervall(intervall) {}
	inline float operator[] (std::size_t index) {
		return static_cast<float>(index) * intervall;
	}
};
template<FloatArray A, FloatArray B>
class LazyCalculateF {
private:
    A samples;
    B times;
    float tau;

public:
    LazyCalculateF(A samples, B times, float tau) : samples(samples), times(times), tau(tau) {}
    inline float operator[] (std::size_t index) {
        return -(SimpleTauFinder::rc_response(times[index], tau) - samples[index]);
    } 
};
template<FloatArray A>
class LazyCalculateF_dtau {
private:
    A times;
    float tau;

public:
    LazyCalculateF_dtau(A times, float tau) : times(times), tau(tau) {}
    inline float operator[] (std::size_t index) {
        return SimpleTauFinder::rc_response_dtau(times[index], tau);
    } 
};

template<FloatArray T>
class LazyCalculatePlusAlpha {
private:
    T arr;
    float alpha;
public:
    LazyCalculatePlusAlpha(T arr, float alpha): arr(arr), alpha(alpha) {}
    inline float operator[] (std::size_t index) {
        if (index == 0) {
            return arr[index] + alpha;
        } else {
            return arr[index];
        }
    }
};

template<FloatArray A, FloatArray B>
class LazyCalculateHouseholder {
private:
    float dot_vx_vx;
    float dot_vx_y;
    A v_x;
    B y;

public:
    LazyCalculateHouseholder(float dot_vx_vx, float dot_vx_y, A v_x, B y): dot_vx_vx(dot_vx_vx),dot_vx_y(dot_vx_y), v_x(v_x), y(y) {}
    inline float operator[] (std::size_t index) {
        return y[index] - (2.f/dot_vx_vx)*dot_vx_y*v_x[index];
    }
};

template<FloatArray A> 
class LazyRemoveFirst {
private: 
    A arr;
public:
    LazyRemoveFirst(A arr): arr(arr) {}

    inline float operator[] (std::size_t index) {
        return arr[index + 1];
    }
};

namespace AdvancedTauFinder {
template<FloatArray A, FloatArray B>
class LazyCalculateF {

private:
    A samples;
    B times;
    float tau;
    float t_0;

public:
    LazyCalculateF(A samples, B times, float tau, float t_0) : samples(samples), times(times), tau(tau), t_0(t_0) {}
    inline float operator[] (std::size_t index) {
        return -(AdvancedTauFinder::rc_response(times[index], tau, t_0) - samples[index]);
    }
};
template<FloatArray A>
class LazyCalculateF_dtau {
private:
    A times;
    float tau;
    float t_0;
public:
    LazyCalculateF_dtau(A times, float tau, float t_0) : times(times), tau(tau), t_0(t_0) {}
    inline float operator[] (std::size_t index) {
        return AdvancedTauFinder::rc_response_dtau(times[index], tau, t_0);
    } 
};

template<FloatArray A>
class LazyCalculateF_dt0{
private:
    A times;
    float tau;
    float t_0;
public:
    LazyCalculateF_dt0(A times, float tau, float t_0) : times(times), tau(tau), t_0(t_0) {}
    inline float operator[] (std::size_t index) {
        return AdvancedTauFinder::rc_response_dt0(times[index], tau, t_0);
    } 
};

}

template<FloatArray T>
inline float norm(T arr, int size) {
    float sum = 0.f;
    for(int i = 0; i<size; i++) {
        float arr_i = arr[i];
        sum += arr_i * arr_i;
    }
    return std::sqrt(sum);
}

template<FloatArray A, FloatArray B> 
inline float dot(A arr1, B arr2, int size) {
    float sum = 0.f;
    for(int i = 0; i<size; i++) {
        sum += arr1[i] * arr2[i];
    }
    return sum;
}
