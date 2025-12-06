extern "C" {
    #include "pi.h"
}

float Pi(int K) {
    if (K <= 0) return 0.0f;
    
    float pi = 0.0f;
    for (int n = 0; n < K; n++) {
        pi += (n % 2 == 0 ? 1.0f : -1.0f) / (2 * n + 1);
    }
    return 4.0f * pi;
}