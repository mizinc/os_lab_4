#include <math.h>
#include <stdio.h>

float Sinintegral(float A, float B, float e) {
    float sum = 0.0;
    float x;
    
    if (e <= 0) {
        printf("Ошибка: шаг должен быть положительным\n");
        return 0.0;
    }
    
    for (x = A; x < B - e; x += e) {
        sum += (sin(x) + sin(x + e)) * e / 2;
    }
    
    if (x < B) {
        sum += (sin(x) + sin(B)) * (B - x) / 2;
    }
    
    return sum;
}

float Pi(int K) {
    float pi = 1.0;
    
    if (K <= 0) {
        printf("Ошибка: K должно быть положительным\n");
        return 0.0;
    }
    
    for (int i = 1; i <= K; i++) {
        float numerator = 4.0 * i * i;
        float denominator = 4.0 * i * i - 1;
        pi *= numerator / denominator;
    }
    
    return 2 * pi;
}