#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

/*
 * Задание 2: Работа с файлами и трассировка strace
 *
 * Сборка в Linux/WSL:
 *   gcc -g -O0 file_trace.c -o file_trace
 *
 * Запуск:
 *   ./file_trace
 *
 * Анализ через strace в Linux/WSL:
 *   strace -e trace=open,openat,write,close ./file_trace
 *
 * Сборка и трассировка в MSYS2:
 *   gcc -g -O0 file_trace.c -o file_trace_msys.exe
 *   strace --mask=syscall -o strace.log ./file_trace_msys.exe
 *   grep -E 'open|write|close' strace.log
 *
 * В strace удобно смотреть вызовы:
 *   open/openat - создание и открытие файла output.txt
 *   write       - запись строк в файл и сообщений в консоль
 *   close       - закрытие файла
 */

static int write_all(int fd, const char *text)
{
    size_t length = strlen(text);
    size_t written = 0;

    while (written < length) {
        ssize_t result = write(fd, text + written, length - written);

        if (result == -1) {
            return -1;
        }

        written += (size_t)result;
    }

    return 0;
}

int main(void)
{
    const char *filename = "output.txt";
    const char *message = "Привет, это тестовая запись!\n";
    char buffer[256];
    time_t now;
    struct tm *local_time;
    char time_text[64];
    pid_t pid;
    int fd;

    fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd == -1) {
        fprintf(stderr, "Ошибка: не удалось создать файл %s: %s\n",
                filename, strerror(errno));
        return 1;
    }

    printf("Файл %s успешно создан.\n", filename);

    if (write_all(fd, message) == -1) {
        fprintf(stderr, "Ошибка записи основной строки: %s\n", strerror(errno));
        close(fd);
        return 1;
    }

    now = time(NULL);
    if (now == (time_t)-1) {
        fprintf(stderr, "Ошибка: не удалось получить текущее время.\n");
        close(fd);
        return 1;
    }

    local_time = localtime(&now);
    if (local_time == NULL) {
        fprintf(stderr, "Ошибка: не удалось преобразовать текущее время.\n");
        close(fd);
        return 1;
    }

    strftime(time_text, sizeof(time_text), "%Y-%m-%d %H:%M:%S", local_time);
    pid = getpid();

    snprintf(buffer, sizeof(buffer), "Текущее время: %s\nPID процесса: %ld\n",
             time_text, (long)pid);

    if (write_all(fd, buffer) == -1) {
        fprintf(stderr, "Ошибка записи времени и PID: %s\n", strerror(errno));
        close(fd);
        return 1;
    }

    for (int i = 1; i <= 5; i++) {
        snprintf(buffer, sizeof(buffer), "Запись в цикле номер %d\n", i);

        if (write_all(fd, buffer) == -1) {
            fprintf(stderr, "Ошибка записи строки %d: %s\n", i, strerror(errno));
            close(fd);
            return 1;
        }
    }

    if (close(fd) == -1) {
        fprintf(stderr, "Ошибка: не удалось закрыть файл %s: %s\n",
                filename, strerror(errno));
        return 1;
    }

    printf("Данные успешно записаны в файл %s.\n", filename);
    printf("Файл корректно закрыт.\n");

    return 0;
}
