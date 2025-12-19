#include <math.h>
#include <stdio.h>

float Sinintegral(float A, float B, float e) {
    float sum = 0.0;
    float x;
    
    if (e <= 0) {
        printf("Ошибка: шаг должен быть положительным\n");
        return 0.0;
    }
    
    for (x = A; x < B; x += e) {
        sum += sin(x) * e;
    }
    
    if (x - e < B) {
        float last_step = B - (x - e);
        sum += sin(x - e) * last_step;
    }
    
    return sum;
}

float Pi(int K) {
    float pi = 0.0;
    
    if (K <= 0) {
        printf("Ошибка: K должно быть положительным\n");
        return 0.0;
    }
    
    for (int i = 0; i < K; i++) {
        if (i % 2 == 0) {
            pi += 1.0 / (2 * i + 1);
        } else {
            pi -= 1.0 / (2 * i + 1);
        }
    }
    
    return 4 * pi;
}