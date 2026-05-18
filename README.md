# Инструменты мониторинга и отладки системного ПО

# Описание
В рамках данной части были изучены и практически применены основные инструменты отладки и анализа системного программного обеспечения в Linux:

gdb — отладчик исходного кода
strace — трассировщик системных вызовов
perf — профилировщик производительности

# Задание 1: Отладка программы с помощью GDB

Файл: factorial.c

*Цель:* Научиться использовать отладчик "gdb" для анализа рекурсивных функций и стека вызовов.

Реализовано:
Рекурсивное вычисление факториала
Программа подготовлена для отладки (-g флаг)
Возможность устанавливать точки останова, пошагово выполнять код и анализировать переменные

Команды:
bash
gcc -g -Wall -Wextra factorial.c -o factorial
gdb ./factorial

# Задание 2: Трассировка системных вызовов с помощью strace

gcc -Wall -Wextra file_write.c -o file_write
./file_write

# Трассировка только файловых операций
strace -e trace=open,write,close,creat ./file_write

# Полная трассировка с сохранением в файл
strace -o trace.log ./file_write
# Команды
gcc -Wall -Wextra file_write.c -o file_write
./file_write

# Трассировка только файловых операций
strace -e trace=open,write,close,creat ./file_write

# Полная трассировка с сохранением в файл
strace -o trace.log ./file_write

# Задание 3: Профилирование производительности с помощью perf
# Сборка с флагами для perf
gcc -g -O2 -fno-omit-frame-pointer perf_profile.c -o perf_profile -lm

# Профилирование
perf record -g ./perf_profile
perf report
