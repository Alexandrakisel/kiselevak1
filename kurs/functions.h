/*
 * functions.h - объ€влени€ вычислительных функций программы:
 * функции Y и V по варианту задани€, общий выбор функции calcF,
 * табулирование tab, график plot и печать строки таблицы.
 */
#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#define EPS 1e-9        /* точность сравнени€ вещественных чисел */
#define PLOT_WIDTH 60   /* ширина графика в символах */
#define PLOT_MAXN 200   /* ограничение на количество точек графика */
#define FIXED_N 10      /* фиксированное количество значений (п. 5б) */

double Y(double x);
double V(double x);
double calcF(int fn, double x);
void   tab(double xL, double xR, double h, int type, int fn);
void   plot(double xL, double xR, double h, int fn);
void   printValueRow(double x, int fn);

#endif /* FUNCTIONS_H */
