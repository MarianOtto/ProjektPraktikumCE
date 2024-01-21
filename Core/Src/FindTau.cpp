#include "FindTau.h"
#include "ArrayDatastructures.h"
#include  <utility>
#include <iostream>
#include "EventLoop.h"
#include "Status.h"
extern Status status;
namespace SimpleTauFinder {
    template <FloatArray A, FloatArray B>
    float determineS(A f_d, B f, int size) {
        //A^T * A
        //here f_d is A
        //Because f_d is a vector A^T * A is a simple scalar product with itself
        float ata = 0.f;
        for (int i = 0; i<size; i++) {
            ata += f_d[i] * f_d[i];
        }

        //A^T * b
        //here f is b
        //Because f and f_d are vectors A^T * b is a simple scalar product
        float atb = 0.f;
        for (int i = 0; i<size; i++) {
            atb += f_d[i] * f[i];
        }

        return atb / ata;

    }

    float determine_tau(float* samples, float* times, int size) {
        for (int magnitude = 1; magnitude < 10; magnitude++) {
            float tau_k = std::pow(10, -magnitude);
            for (int i = 0; i<100; i++) {
                float s = determineS(LazyCalculateF_dtau(times, tau_k), LazyCalculateF(samples, times, tau_k), size);
                tau_k += s;
                if (s == 0.f) {break;}
            }
            if (std::abs(tau_k) < 1) {
                return tau_k;
            }
        }
        return 0.0;
    }

}


namespace AdvancedTauFinder {

    template<FloatArray A, FloatArray B, FloatArray C>
    std::pair<float, float> determineS(A f_dtau, B f_dt, C f, int size) {
        float alpha_1 = norm(f_dtau, size);
        if (f_dtau[0] < 0) {
            alpha_1 *= -1;
        }

        LazyCalculatePlusAlpha v_1(f_dtau, alpha_1);
        float dot_v1_v1 = dot(v_1,v_1, size);
        float dot_v1_y2 = dot(v_1, f_dt,size);
        float dot_v1_b = dot(v_1, f, size);
        LazyCalculateHouseholder Q_v1_y2(dot_v1_v1, dot_v1_y2, v_1, f_dt);
        LazyCalculateHouseholder Q_v1_b(dot_v1_v1, dot_v1_b, v_1, f);

        LazyRemoveFirst second_vec(Q_v1_y2);
        LazyRemoveFirst second_b(Q_v1_b);
        float alpha_2 = norm(second_vec, size-1);
        if (second_vec[0] < 0) {
            alpha_2 *= -1;
        }
        LazyCalculatePlusAlpha v_2(second_vec, alpha_2);
        float dot_v2_v2 = dot(v_2, v_2, size-1);
        float dot_v2_b2 = dot(v_2, second_b, size-1);
        LazyCalculateHouseholder Q_v2_b2(dot_v2_v2, dot_v2_b2, v_2, second_b);

        float matrix1_1 = -alpha_1;
        float matrix2_1 = Q_v1_y2[0];
        float matrix2_2 = -alpha_2;
        float b_1 = Q_v1_b[0];
        float b_2 = Q_v2_b2[0];

        std::pair<float,float> result;
        result.second = b_2 / matrix2_2;
        result.first = (b_1 - result.second*matrix2_1) / matrix1_1;

        return result;



    }
    static float fdtau_arr[10000];
    static float fdt0_arr[10000];
    static float f_arr[10000];
    float determine_tau(LazyFloatCastAndScale values, LazyGenerateTime times, int size) {
    	for (int i = 0; i<size; i++) {
    		f_arr[i] = values[i];
    		fdtau_arr[i] = times[i];
    	}
        for(int magnitude = 9; magnitude >= 1; magnitude--) {
            float tau_k = std::pow(10, -magnitude);
            float t_0_k = 0;
            for (int i = 0; i<50; i++) {
            	LazyCalculateF_dtau fdtau(times, tau_k, t_0_k);
            	LazyCalculateF_dt0 fdt0(times, tau_k, t_0_k);
            	LazyCalculateF f(values, times, tau_k, t_0_k);

            	for (int i = 0; i < size; i++) {
            		fdtau_arr[i] = fdtau[i];
            		fdt0_arr[i] = fdt0[i];
            		f_arr[i] = f[i];
            	}

                std::pair s = determineS(fdtau_arr, fdt0_arr,f_arr, size);
                //std::cout << s.first << " " << s.second << std::endl;
                tau_k += s.first;
                t_0_k += s.second;
                if (s.first == 0.f && s.second == 0.f) {break;}
                if (std::isnan(s.first) || std::isnan(s.second)) {break;}
                if (std::abs(tau_k) > 10 || std::abs(t_0_k) > 10) {break;}
                if (std::abs(s.first) < 10e-10 && std::abs(s.second) < 10e-10) {break;}
                processEvents();
                if (status.getStatus() == StatusType::abort) {
                	return 0.f;
                }
            }
            if (std::abs(tau_k) < 1) {
                return tau_k;
            }
        }
        return 0.f;
    }

    void test_householder() {
        //float first[] = {-1.f, 2.f, 2.f, -4.f};
        //float second[] = {2.8333f, 1.f, 0.f, 0.f};
        //float b[] = {-6.f, 5.f, -5.f, 9.f};

        float first[] = {1.f, 3.f, 5.f, 7.f};
        float second[] = {2.f, 4.f, 6.f, 8.f};
        float b[] = {10.f, 11.f, 12.f, 13.f}; 

        auto res = AdvancedTauFinder::determineS(first, second, b, 4);

        std::cout << res.first << " " << res.second << std::endl;
    }
}
