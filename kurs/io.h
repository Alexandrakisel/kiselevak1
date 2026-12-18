/*
 * io.h - объ€влени€ функций безопасного ввода и диалога:
 * проверенный ввод чисел, выбор функции, ввод границ интервала.
 */
#ifndef IO_H
#define IO_H

int  readDouble(double *value);
int  readInt(int *value);
int  askFunction(void);
void askInterval(double *xL, double *xR, double *h, int *type);

#endif /* IO_H */
