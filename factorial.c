#include <stdio.h>

/*
 * Задание 1: Факториал и отладка с gdb
 *
 * Сборка с отладочной информацией:
 *   gcc -g -O0 factorial.c -o factorial
 *
 * Пример отладки в gdb:
 *   gdb ./factorial
 *   break factorial        // точка останова на функции factorial()
 *   run                    // запуск программы
 *   next                   // выполнить следующую строку
 *   print n                // посмотреть значение n
 *   print result           // посмотреть текущее значение result
 *   display result         // автоматически показывать result после каждого шага
 *   continue               // продолжить выполнение программы
 */

long long factorial(int n)
{
    long long result = 1;

    /* В gdb удобно выполнять цикл командой next и следить за result. */
    for (int i = 1; i <= n; i++) {
        result *= i;
    }

    return result;
}

int main(void)
{
    int n;

    printf("Введите число для вычисления факториала (0-20): ");

    if (scanf("%d", &n) != 1) {
        /* Если ввод некорректный, используем примерное большое число. */
        n = 10;
        printf("Некорректный ввод. Используется число %d.\n", n);
    }

    if (n < 0) {
        printf("Факториал отрицательного числа не определен.\n");
        return 1;
    }

    if (n > 20) {
        printf("Слишком большое число. Для long long используйте значение не больше 20.\n");
        return 1;
    }

    printf("%d! = %lld\n", n, factorial(n));

    return 0;
}
