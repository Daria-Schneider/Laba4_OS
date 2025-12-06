#include <cstdlib>
#include <cstring>
#include <algorithm>

extern "C" {
    #include "translation.h"
}

char* translation(long x) {
    if (x == 0) {
        char* result = (char*)malloc(2);
        result[0] = '0';
        result[1] = '\0';
        return result;
    }
    
    bool is_negative = false;
    if (x < 0) {
        is_negative = true;
        x = -x;
    }
    
    int len = 0;
    long temp = x;
    while (temp > 0) {
        temp /= 3;
        len++;
    }
    
    if (is_negative) len++;
    
    char* result = (char*)malloc(len + 1);
    int idx = 0;
    
    if (is_negative) {
        result[idx++] = '-';
    }
    
    int start = idx;
    while (x > 0) {
        result[idx++] = (x % 3) + '0';
        x /= 3;
    }
    result[idx] = '\0';
    
    std::reverse(result + start, result + idx);
    
    return result;
}

void free_translation_result(char* ptr) {
    free(ptr);
}