extern "C" {
    #include "pi.h"
}

float Pi(int K) {
    if (K <= 0) return 0.0f;
    
    float pi = 1.0f;
    for (int n = 1; n <= K; n++) {
        float numerator = 4.0f * n * n;
        float denominator = numerator - 1.0f;
        pi *= numerator / denominator;
    }
    return 2.0f * pi;
}