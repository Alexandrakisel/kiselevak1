/* ============================================================
   Модуль: menu.h
   Назначение: объявление обработчиков пунктов главного меню.
   ============================================================ */

#ifndef MENU_H
#define MENU_H

void menuPoint(int item);   /* пункты 1 и 2: значение функции в точке */
void menuTab(void);         /* пункт 3: табулирование */
void menuPlot(void);        /* пункт 4: график */
void menuValues(void);      /* пункт 5: расчёт значений (а, б, в) */
void valuesByList(int fn);  /* 5а: заданный набор x */
void valuesByStep(int fn);  /* 5б: xmin, dx, n = 10 */
void valuesByRandom(int fn);/* 5в: N случайных x из интервала */

#endif /* MENU_H */
