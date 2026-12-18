/* ============================================================
   Модуль: array.c
   Назначение: реализация обработки одномерного целочисленного
   массива (задание ПЗ 3): количество и сумма элементов,
   которые делятся на 5 и не делятся на 7.
   ============================================================ */

#include <stdio.h>
#include "array.h"
#include "io.h"

/* Ввод массива с клавиатуры. Возвращает 1 при успехе, 0 при ошибке. */
int askArray(int a[], int *n)
{
    int i;

    printf("Введите количество элементов массива (1..%d):\n", ARR_MAXN);
    if (!readInt(n))
    {
        return 0;
    }
    if (*n < 1 || *n > ARR_MAXN)
    {
        printf("Ошибка: количество элементов должно быть от 1 до %d\n", ARR_MAXN);
        return 0;
    }

    printf("Введите %d целых элементов:\n", *n);
    for (i = 0; i < *n; i++)
    {
        printf("a[%d] = ", i + 1);
        if (!readInt(&a[i]))
        {
            return 0;
        }
    }
    return 1;
}

/*
   Подсчёт количества элементов, делящихся на 5 и не делящихся на 7.
   Условие отбора: a[i] % 5 == 0 И a[i] % 7 != 0.
   Сумма найденных элементов записывается в *sum.
   Возвращает количество (может быть 0 - тогда sum тоже равна 0).
*/
int countSum5not7(const int a[], int n, int *sum)
{
    int i;
    int count;

    count = 0;
    *sum = 0;

    for (i = 0; i < n; i++)
    {
        if (a[i] % 5 == 0 && a[i] % 7 != 0)
        {
            count = count + 1;
            *sum = *sum + a[i];
        }
    }

    return count;
}

/* Пункт меню 6: диалог обработки массива */
void menuArray(void)
{
    int a[ARR_MAXN];
    int n;
    int count;
    int sum;

    if (!askArray(a, &n))
    {
        return;
    }

    count = countSum5not7(a, n, &sum);

    printf("Элементов, делящихся на 5 и не делящихся на 7: %d\n", count);
    printf("Их сумма: %d\n", sum);
}
