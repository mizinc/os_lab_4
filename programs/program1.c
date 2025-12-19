#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/math_functions.h"

int main() {
    char command[256];
    printf("=== Программа 1 (статические библиотеки) ===\n");
    printf("Доступные команды:\n");
    printf("  1 A B e  - вычислить интеграл sin(x) от A до B с шагом e\n");
    printf("  2 K      - вычислить число π с K итерациями\n");
    printf("  exit     - выйти из программы\n");
    printf("Используется реализация: Метод прямоугольников + Ряд Лейбница\n\n");
    
    while (1) {
        printf("> ");
        
        if (fgets(command, sizeof(command), stdin) == NULL) {
            break;
        }
        
        command[strcspn(command, "\n")] = '\0';
        
        if (strcmp(command, "exit") == 0 || strcmp(command, "quit") == 0) {
            break;
        }
        
        if (command[0] == '1') {
            float A, B, e;
            if (sscanf(command, "1 %f %f %f", &A, &B, &e) == 3) {
                if (A >= B) {
                    printf("Ошибка: A должно быть меньше B\n");
                } else if (e <= 0) {
                    printf("Ошибка: шаг должен быть положительным\n");
                } else {
                    float result = Sinintegral(A, B, e);
                    printf("Результат: ∫sin(x)dx от %.4f до %.4f (шаг %.6f) = %.6f\n", 
                           A, B, e, result);
                }
            } else {
                printf("Ошибка: неверный формат команды. Используйте: 1 A B e\n");
            }
        }
        else if (command[0] == '2') {
            int K;
            if (sscanf(command, "2 %d", &K) == 1) {
                if (K <= 0) {
                    printf("Ошибка: K должно быть положительным\n");
                } else {
                    float result = Pi(K);
                    printf("Результат: π с %d итерациями = %.10f\n", K, result);
                }
            } else {
                printf("Ошибка: неверный формат команды. Используйте: 2 K\n");
            }
        }
        else if (strlen(command) > 0) {
            printf("Неизвестная команда. Доступные команды: 1, 2, exit\n");
        }
    }
    
    printf("Выход из программы.\n");
    return 0;
}