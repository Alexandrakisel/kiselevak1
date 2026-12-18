/* ============================================================
   Модуль: functions.c
   Назначение: реализация вычисляемых функций Y и V, общей
   функции выбора calcF, табулирования, построения графика
   и печати строки таблицы значений.
   ============================================================ */

#include <stdio.h>
#include <math.h>
#include "functions.h"

/* ---------- вычисление функций ---------- */

/* Единая точка выбора функции по номеру: 1 - Y, 2 - V */
double calcF(int fn, double x)
{
    if (fn == 1)
    {
        return Y(x);
    }
    return V(x);
}

/*
   Y(x) = sin(x^2 + 1/x + x^(1/3)) / tan(e^(cos(sqrt(x)))) * 1e-6
   ОДЗ: x > 0; кроме того, при cos(z) = 0 или tan(z) = 0 функция
   не определена - в этих случаях возвращается NAN.
*/
double Y(double x)
{
    double q1;
    double expo;
    double z;
    double q2;

    if (x <= 0.0)
    {
        return NAN;   /* 1/x и sqrt(x) не определены при x <= 0 */
    }

    q1 = sin(pow(x, 2.0) + 1.0 / x + pow(x, 1.0 / 3.0));
    expo = cos(sqrt(x));
    z = exp(expo);

    if (fabs(cos(z)) < EPS)   /* tan(z) даёт деление на ноль */
    {
        return NAN;
    }
    q2 = tan(z);

    /* Страховка: tan(z) здесь всегда != 0, т.к. z лежит в [1/e; e] */
    if (fabs(q2) < EPS)
    {
        return NAN;
    }

    return q1 / q2 * 1e-6;
}

/*
   V(x) = 2*cos^3(x^2) + sin^2(x^3) - 0.08*phi,
   phi = x^3 + 0.2 при x < 1, иначе phi = 2x.
   V определена на всей числовой оси - NAN здесь возникнуть не может.
*/
double V(double x)
{
    double phi;
    if (x < 1.0)
    {
        phi = pow(x, 3.0) + 0.2;
    }
    else
    {
        phi = 2.0 * x;
    }

    return 2.0 * pow(cos(pow(x, 2.0)), 3.0) + pow(sin(pow(x, 3.0)), 2.0) - 0.08 * phi;
}

/* ---------- табулирование ---------- */

void tab(double xL, double xR, double h, int type, int fn)
{
    double x;
    int inL;
    int inR;
    int okL;
    int okR;

    inL = (type == 2 || type == 4);  /* левая граница включена */
    inR = (type == 3 || type == 4);  /* правая граница включена */

    printf("\n+-----------------+-------------------------+\n");
    printf("|        x        |        f(x)             |\n");
    printf("+-----------------+-------------------------+\n");

    x = xL;

    while (x <= xR)
    {
        okL = inL || (x - xL) > EPS;
        okR = inR || (xR - x) > EPS;

        if (okL && okR)
        {
            printValueRow(x, fn);
        }

        x += h;
    }

    printf("+-----------------+-------------------------+\n");
}

/* ---------- график ---------- */

void plot(double xL, double xR, double h, int fn)
{
    double x;
    double vals[PLOT_MAXN];
    double ymin;
    double ymax;
    int n;
    int i;
    int j;
    int col;
    int seen;

    /* 1-й проход: накопление значений функции */
    n = 0;
    x = xL;
    while (x <= xR && n < PLOT_MAXN)
    {
        vals[n] = calcF(fn, x);
        n++;
        x += h;
    }

    /* Поиск min/max с пропуском неопределённых (NAN) точек */
    seen = 0;
    for (i = 0; i < n; i++)
    {
        if (isnan(vals[i]))
        {
            continue;
        }
        if (!seen)
        {
            ymin = vals[i];
            ymax = vals[i];
            seen = 1;
        }
        else
        {
            if (vals[i] < ymin)
            {
                ymin = vals[i];
            }
            if (vals[i] > ymax)
            {
                ymax = vals[i];
            }
        }
    }

    if (!seen)
    {
        printf("Все значения не определены, график построить нельзя\n");
        return;
    }
    if (ymax - ymin < EPS)   /* защита от вырожденного масштаба */
    {
        ymax = ymax + 1.0;
    }

    /* 2-й проход: отрисовка */
    printf("\nГрафик f(x) на [%g; %g], шаг %g\n", xL, xR, h);
    for (i = 0; i < n; i++)
    {
        x = xL + i * h;

        if (isnan(vals[i]))
        {
            printf("%10.4f |  x (не определено)\n", x);
            continue;
        }

        col = (int)((vals[i] - ymin) / (ymax - ymin) * (PLOT_WIDTH - 1) + 0.5);
        printf("%10.4f |", x);
        for (j = 0; j < col; j++)
        {
            printf(" ");
        }
        printf("*\n");
    }
}

/* ---------- печать одной строки таблицы ---------- */

/* Печать одной строки: x и f(x) - общая для табулирования и пункта 5 */
void printValueRow(double x, int fn)
{
    double y;

    y = calcF(fn, x);
    if (isnan(y))
    {
        printf("| %15.4f |     не определено      |\n", x);
    }
    else
    {
        printf("| %15.4f | %23.6e |\n", x, y);
    }
}
