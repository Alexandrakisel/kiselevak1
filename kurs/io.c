/*
 * io.c - модуль безопасного ввода и диалога с пользователем:
 * проверка корректности ввода чисел, выбор функции Y/V,
 * ввод границ интервала и его типа для табулирования и графика.
 */
#include <stdio.h>

#include "functions.h"   /* EPS */
#include "io.h"

int readDouble(double *value)
{
    if (scanf("%lf", value) != 1)
    {
        while (getchar() != '\n');
        printf("Ошибка ввода: нужно число.\n");
        return 0;
    }
    return 1;
}

int readInt(int *value)
{
    if (scanf("%d", value) != 1)
    {
        while (getchar() != '\n');
        printf("Ошибка ввода: нужно целое число.\n");
        return 0;
    }
    return 1;
}

int askFunction(void)
{
    int fn;

    printf("Какую функцию?\n");
    printf("  1 - Y\n");
    printf("  2 - V\n");
    printf("Введите номер (1-2): ");

    if (!readInt(&fn))
    {
        return 0;
    }
    if (fn < 1 || fn > 2)
    {
        printf("Ошибка: номер функции должен быть 1 или 2\n");
        return 0;
    }
    return fn;
}

/* Общий ввод границ и шага для табулирования и графика.
   При любой ошибке ввода *type = 0 - вызывающий код это проверяет. */
void askInterval(double *xL, double *xR, double *h, int *type)
{
    printf("Введите xL (левое значение):\n");
    if (!readDouble(xL))
    {
        *type = 0;
        return;
    }

    printf("Введите xR (правое значение):\n");
    if (!readDouble(xR))
    {
        *type = 0;
        return;
    }

    if (*xL > *xR + EPS)
    {
        printf("Ошибка: должно выполняться xL <= xR\n");
        *type = 0;
        return;
    }

    printf("Введите h (шаг):\n");
    if (!readDouble(h))
    {
        *type = 0;
        return;
    }

    if (*h <= 0.0)
    {
        printf("Ошибка: шаг h должен быть > 0\n");
        *type = 0;
        return;
    }

    printf("Тип интервала\n");
    printf("  1 - (xL, xR)\n");
    printf("  2 - [xL, xR)\n");
    printf("  3 - (xL, xR]\n");
    printf("  4 - [xL, xR]\n");
    printf("Введите тип (1-4): ");

    if (!readInt(type))
    {
        return;
    }
    if (*type < 1 || *type > 4)
    {
        printf("Ошибка: тип интервала должен быть 1..4\n");
        *type = 0;
        return;
    }
}
