#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>

typedef float (*SinintegralFunc)(float, float, float);
typedef float (*PiFunc)(int);

SinintegralFunc Sinintegral = NULL;
PiFunc Pi = NULL;

void* lib_handle = NULL;

const char* lib_paths[] = {
    "./libmethod1.so",  // Метод 1: прямоугольники + Лейбниц
    "./libmethod2.so"   // Метод 2: трапеции + Валлис
};

const char* method_names[] = {
    "Метод прямоугольников + Ряд Лейбница",
    "Метод трапеций + Формула Валлиса"
};

int current_method = 0;

int load_library(int method_index) {
    if (lib_handle != NULL) {
        dlclose(lib_handle);
        Sinintegral = NULL;
        Pi = NULL;
    }
    
    lib_handle = dlopen(lib_paths[method_index], RTLD_LAZY);
    if (!lib_handle) {
        fprintf(stderr, "Ошибка загрузки библиотеки %s: %s\n", 
                lib_paths[method_index], dlerror());
        return 0;
    }
    
    Sinintegral = (SinintegralFunc)dlsym(lib_handle, "Sinintegral");
    Pi = (PiFunc)dlsym(lib_handle, "Pi");
    
    if (!Sinintegral || !Pi) {
        fprintf(stderr, "Ошибка загрузки функций: %s\n", dlerror());
        dlclose(lib_handle);
        lib_handle = NULL;
        return 0;
    }
    
    current_method = method_index;
    
    return 1;
}

int main() {
    printf("=== Программа 2 (динамические библиотеки) ===\n");
    printf("Доступные команды:\n");
    printf("  0         - переключить метод реализации\n");
    printf("  1 A B e   - вычислить интеграл sin(x) от A до B с шагом e\n");
    printf("  2 K       - вычислить число π с K итерациями\n");
    printf("  exit      - выйти из программы\n");
    
    if (!load_library(0)) {
        fprintf(stderr, "Не удалось загрузить библиотеку. Завершение работы.\n");
        return 1;
    }
    
    printf("Текущая реализация: %s\n\n", method_names[current_method]);
    
    char command[256];
    while (1) {
        printf("> ");
        
        if (fgets(command, sizeof(command), stdin) == NULL) {
            break;
        }
        
        command[strcspn(command, "\n")] = '\0';
        
        if (strcmp(command, "exit") == 0 || strcmp(command, "quit") == 0) {
            break;
        }
        
        if (strcmp(command, "0") == 0) {
            int new_method = (current_method + 1) % 2;
            if (load_library(new_method)) {
                printf("Переключено на: %s\n", method_names[new_method]);
            } else {
                printf("Ошибка переключения. Остаюсь на текущем методе.\n");
            }
        }
        else if (command[0] == '1') {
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
            printf("Неизвестная команда. Доступные команды: 0, 1, 2, exit\n");
        }
    }
    
    if (lib_handle != NULL) {
        dlclose(lib_handle);
    }
    
    printf("Выход из программы.\n");
    return 0;
}