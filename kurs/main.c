/* ============================================================
   Модуль: main.c
   Назначение: главный модуль программы - главное меню и цикл
   работы программы. Обрабатывает выбор пункта меню и вызывает
   соответствующие обработчики из модулей menu и array.
   ============================================================ */

#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>     /* time для srand */
#include <windows.h>

#include "menu.h"
#include "array.h"
#include "io.h"   /* readInt */

int main(void)
{
    int item;
    int running;
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_CTYPE, "Rus");
    srand((unsigned)time(NULL));   /* настройка генератора случайных чисел */

    running = 1;
    while (running)
    {
        printf("\n===== МЕНЮ =====\n");
        printf("  1 - вычислить Y в точке\n");
        printf("  2 - вычислить V в точке\n");
        printf("  3 - табулирование функции\n");
        printf("  4 - график функции\n");
        printf("  5 - расчет значений функции (набор x / с шагом / случайные)\n");
        printf("  6 - массив: количество и сумма элементов,\n");
        printf("      делящихся на 5 и не делящихся на 7 (ПЗ 3)\n");
        printf("  0 - выход\n");
        printf("Выберите пункт: ");

        if (!readInt(&item))
        {
            continue;
        }

        switch (item)
        {
        case 1:
        case 2:
            menuPoint(item);
            break;
        case 3:
            menuTab();
            break;
        case 4:
            menuPlot();
            break;
        case 5:
            menuValues();
            break;
        case 6:
            menuArray();
            break;
        case 0:
            running = 0;
            break;
        default:
            printf("Ошибка: пункта %d нет в меню\n", item);
            break;
        }
    }

    return 0;
}
