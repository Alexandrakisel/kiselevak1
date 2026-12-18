/*
 * menu.c - модуль обработчиков пунктов меню:
 * диалог для каждого режима работы, организация расчетов
 * по заданному набору x, с постоянным шагом и по случайным значениям.
 */
#include <stdio.h>
#include <stdlib.h>   /* rand */
#include <math.h>     /* isnan */

#include "functions.h"
#include "io.h"
#include "menu.h"

/* ---------- обработчики пунктов меню ---------- */

void menuPoint(int item)
{
    double x;
    double y;

    printf("Введите x:\n");
    if (!readDouble(&x))
    {
        return;
    }

    y = calcF(item, x);
    if (isnan(y))
    {
        printf("f(%g) не определено в этой точке\n", x);
    }
    else
    {
        printf("%c(%g) = %e\n", (item == 1) ? 'Y' : 'V', x, y);
    }
}

void menuTab(void)
{
    double xL;
    double xR;
    double h;
    int type;
    int fn;

    askInterval(&xL, &xR, &h, &type);
    if (type == 0)
    {
        return;
    }

    fn = askFunction();
    if (fn == 0)
    {
        return;
    }

    tab(xL, xR, h, type, fn);
}

void menuPlot(void)
{
    double xL;
    double xR;
    double h;
    int type;
    int fn;

    askInterval(&xL, &xR, &h, &type);
    if (type == 0)
    {
        return;
    }

    fn = askFunction();
    if (fn == 0)
    {
        return;
    }

    plot(xL, xR, h, fn);
}

/* ---------- пункт 5: режимы расчета значений ---------- */

void menuValues(void)
{
    int mode;
    int fn;

    printf("\nРасчет значений функции:\n");
    printf("  1 - по заданному набору значений x\n");
    printf("  2 - от xmin с шагом dx (n = %d значений)\n", FIXED_N);
    printf("  3 - N случайных значений из интервала (xmin, xmax)\n");
    printf("Выберите режим (1-3): ");

    if (!readInt(&mode))
    {
        return;
    }
    if (mode < 1 || mode > 3)
    {
        printf("Ошибка: режим должен быть 1..3\n");
        return;
    }

    fn = askFunction();
    if (fn == 0)
    {
        return;
    }

    if (mode == 1)
    {
        valuesByList(fn);
    }
    else if (mode == 2)
    {
        valuesByStep(fn);
    }
    else
    {
        valuesByRandom(fn);
    }
}

/* 5а. Пользователь сам вводит столько x, сколько хочет (сначала количество) */
void valuesByList(int fn)
{
    int n;
    int i;
    double x;

    printf("Сколько значений x вы введете?\n");
    if (!readInt(&n))
    {
        return;
    }
    if (n <= 0)
    {
        printf("Ошибка: количество значений должно быть > 0\n");
        return;
    }

    printf("\n+-----------------+-------------------------+\n");
    printf("|        x        |        f(x)             |\n");
    printf("+-----------------+-------------------------+\n");

    for (i = 0; i < n; i++)
    {
        printf("Введите x[%d]:\n", i + 1);
        if (!readDouble(&x))
        {
            printf("Ввод прерван на значении %d\n", i + 1);
            break;
        }
        printValueRow(x, fn);
    }

    printf("+-----------------+-------------------------+\n");
}

/* 5б. От xmin с шагом dx, фиксированное количество значений n = FIXED_N */
void valuesByStep(int fn)
{
    double xmin;
    double dx;
    double x;
    int i;

    printf("Введите xmin (начальное значение):\n");
    if (!readDouble(&xmin))
    {
        return;
    }

    printf("Введите dx (шаг):\n");
    if (!readDouble(&dx))
    {
        return;
    }
    if (dx == 0.0)
    {
        printf("Ошибка: шаг dx не должен быть равен 0\n");
        return;
    }

    printf("\n+-----------------+-------------------------+\n");
    printf("|        x        |        f(x)             |\n");
    printf("+-----------------+-------------------------+\n");

    for (i = 0; i < FIXED_N; i++)
    {
        x = xmin + i * dx;
        printValueRow(x, fn);
    }

    printf("+-----------------+-------------------------+\n");
}

/* 5в. N случайных значений в интервале (xmin, xmax) */
void valuesByRandom(int fn)
{
    double xmin;
    double xmax;
    double x;
    int n;
    int i;

    printf("Введите xmin:\n");
    if (!readDouble(&xmin))
    {
        return;
    }

    printf("Введите xmax:\n");
    if (!readDouble(&xmax))
    {
        return;
    }

    if (xmin > xmax + EPS)
    {
        printf("Ошибка: должно выполняться xmin <= xmax\n");
        return;
    }

    printf("Введите N (количество случайных значений):\n");
    if (!readInt(&n))
    {
        return;
    }
    if (n <= 0)
    {
        printf("Ошибка: N должно быть > 0\n");
        return;
    }

    printf("\n+-----------------+-------------------------+\n");
    printf("|        x        |        f(x)             |\n");
    printf("+-----------------+-------------------------+\n");

    for (i = 0; i < n; i++)
    {
        x = xmin + (double)rand() / RAND_MAX * (xmax - xmin);
        printValueRow(x, fn);
    }

    printf("+-----------------+-------------------------+\n");
}
