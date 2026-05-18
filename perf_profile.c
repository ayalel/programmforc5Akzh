#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*
 * Задание 3: Профилирование программы с помощью perf
 *
 * Программа умножает две матрицы N x N. По умолчанию N = 500.
 * Чтобы perf собрал больше данных, умножение повторяется 10 раз.
 * Память для матриц выделяется динамически через malloc/calloc.
 *
 * Сборка для профилирования в Linux/WSL:
 *   gcc -g -O2 -fno-omit-frame-pointer perf_profile.c -o perf_profile
 *
 * Запуск:
 *   ./perf_profile
 *   ./perf_profile 700 5    // N = 700, повторов = 5
 *
 * Профилирование:
 *   perf record ./perf_profile
 *   perf report
 *
 * Предполагаемые hot spots:
 *   1. Функция multiply_matrices()
 *   2. Внутренний цикл for (int j = 0; j < n; j++)
 *
 * Именно там выполняется основная работа: много операций умножения
 * и сложения элементов матриц.
 */

#if defined(__GNUC__)
#define NOINLINE __attribute__((noinline))
#else
#define NOINLINE
#endif

static double seconds_between(clock_t start, clock_t end)
{
    return (double)(end - start) / CLOCKS_PER_SEC;
}

static void fill_matrix(double *matrix, int n, double offset)
{
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            matrix[i * n + j] = ((i + j) % 100) / 100.0 + offset;
        }
    }
}

static NOINLINE void multiply_matrices(const double *a,
                                       const double *b,
                                       double *c,
                                       int n)
{
    /*
     * Горячий участок для perf:
     * тройной цикл выполняет N * N * N операций.
     * При N = 500 это 125 000 000 проходов внутренней части.
     */
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < n; k++) {
            double a_value = a[i * n + k];

            for (int j = 0; j < n; j++) {
                c[i * n + j] += a_value * b[k * n + j];
            }
        }
    }
}

static double calculate_checksum(const double *matrix, int n)
{
    double checksum = 0.0;

    for (int i = 0; i < n * n; i++) {
        checksum += matrix[i];
    }

    return checksum;
}

int main(int argc, char *argv[])
{
    int n = 500;
    int repeats = 10;
    size_t elements;
    size_t bytes;
    double *a;
    double *b;
    double *c;
    clock_t start;
    clock_t end;
    double checksum;

    if (argc > 1) {
        n = atoi(argv[1]);
        if (n <= 0) {
            fprintf(stderr, "Ошибка: размер матрицы должен быть положительным.\n");
            return 1;
        }
    }

    if (argc > 2) {
        repeats = atoi(argv[2]);
        if (repeats <= 0) {
            fprintf(stderr, "Ошибка: количество повторов должно быть положительным.\n");
            return 1;
        }
    }

    elements = (size_t)n * (size_t)n;
    bytes = elements * sizeof(double);

    a = malloc(bytes);
    b = malloc(bytes);
    c = calloc(elements, sizeof(double));

    if (a == NULL || b == NULL || c == NULL) {
        fprintf(stderr, "Ошибка: не удалось выделить память для матриц.\n");
        free(a);
        free(b);
        free(c);
        return 1;
    }

    printf("Размер матриц: %d x %d\n", n, n);
    printf("Количество повторов умножения: %d\n", repeats);
    printf("Выделено памяти: %.2f МБ\n", (3.0 * bytes) / (1024.0 * 1024.0));

    fill_matrix(a, n, 0.1);
    fill_matrix(b, n, 0.2);

    start = clock();
    for (int repeat = 1; repeat <= repeats; repeat++) {
        multiply_matrices(a, b, c, n);
    }
    end = clock();

    checksum = calculate_checksum(c, n);

    printf("Контрольная сумма: %.3f\n", checksum);
    printf("Время вычислений: %.3f секунд\n", seconds_between(start, end));

    free(a);
    free(b);
    free(c);

    return 0;
}
