/* product.c */

/*
 * Реализация функций для работы с массивом структур PRODUCT.
 * Сервер: предоставляет все операции над продуктами.
 */

#include <stdio.h>
#include <string.h>
#include <time.h>
#include "product.h"

/*
 * Возвращает текущую дату.
 */
Date
today_date(void)
{
        time_t  t = time(NULL);
        struct tm *tm_info = localtime(&t);
        Date    d;

        d.day   = tm_info->tm_mday;
        d.month = tm_info->tm_mon + 1;
        d.year  = tm_info->tm_year + 1900;
        return d;
}

/*
 * Переводит дату в количество дней от 0.
 * Используется для сравнения дат.
 */
int
date_to_days(Date d)
{
        return d.year * 365 + d.month * 30 + d.day;
}

/*
 * Проверяет, истёк ли срок годности продукта.
 * Возвращает 1 если истёк, 0 если нет.
 */
int
is_expired(PRODUCT *p)
{
        Date    today = today_date();
        int     prod  = date_to_days(p->prod_date);
        int     now   = date_to_days(today);

        return (now - prod) >= p->shelf_days;
}

/*
 * Возвращает количество дней до истечения срока годности.
 * Отрицательное значение означает, что срок уже истёк.
 */
int
days_until_expiry(PRODUCT *p)
{
        Date    today = today_date();
        int     prod  = date_to_days(p->prod_date);
        int     now   = date_to_days(today);

        return p->shelf_days - (now - prod);
}

/*
 * Ввод данных о продуктах с клавиатуры.
 * Возвращает количество введённых записей.
 */
int
create_products(PRODUCT products[], int max)
{
        int n;

        printf("Введите количество продуктов (не более %d): ", max);
        scanf("%d", &n);
        if (n > max)
                n = max;

        for (int i = 0; i < n; i++) {
                printf("\n--- Продукт %d ---\n", i + 1);

                printf("Наименование: ");
                scanf(" %99[^\n]", products[i].name);

                printf("Цена: ");
                scanf("%lf", &products[i].price);

                printf("Дата производства (дд мм гггг): ");
                scanf("%d %d %d",
                        &products[i].prod_date.day,
                        &products[i].prod_date.month,
                        &products[i].prod_date.year);

                printf("Срок годности (дней): ");
                scanf("%d", &products[i].shelf_days);

                printf("Количество: ");
                scanf("%d", &products[i].quantity);

                printf("Производитель: ");
                scanf(" %99[^\n]", products[i].producer);
        }
        return n;
}

/*
 * Сортировка массива продуктов по дате производства (по возрастанию).
 * Метод: пузырьковая сортировка.
 */
void
sort_by_prod_date(PRODUCT products[], int n)
{
        PRODUCT tmp;

        for (int i = 0; i < n - 1; i++) {
                for (int j = 0; j < n - i - 1; j++) {
                        if (date_to_days(products[j].prod_date) >
                            date_to_days(products[j + 1].prod_date)) {
                                tmp            = products[j];
                                products[j]    = products[j + 1];
                                products[j + 1] = tmp;
                        }
                }
        }
}

/*
 * Вывод всех продуктов в виде таблицы.
 */
void
print_all(PRODUCT products[], int n)
{
        printf("\n%-20s %8s %12s %8s %10s %20s\n",
                "Наименование", "Цена", "Дата пр-ва",
                "Срок(дн)", "Кол-во", "Производитель");
        printf("%s\n", "--------------------------------------------"
                "--------------------------------------");

        for (int i = 0; i < n; i++) {
                printf("%-20s %8.2f %02d.%02d.%04d %8d %10d %20s\n",
                        products[i].name,
                        products[i].price,
                        products[i].prod_date.day,
                        products[i].prod_date.month,
                        products[i].prod_date.year,
                        products[i].shelf_days,
                        products[i].quantity,
                        products[i].producer);
        }
}

/*
 * Вывод товаров, срок годности которых истекает
 * в течение заданного количества дней (days).
 */
void
print_expiring_soon(PRODUCT products[], int n, int days)
{
        int found = 0;

        printf("\nТовары, срок годности которых истекает через %d дней:\n",
                days);

        for (int i = 0; i < n; i++) {
                int remaining = days_until_expiry(&products[i]);

                if (remaining >= 0 && remaining <= days) {
                        printf("  %s (производитель: %s) — осталось %d дн., цена: %.2f\n",
                                products[i].name,
                                products[i].producer,
                                remaining,
                                products[i].price);
                        found = 1;
                }
        }
        if (!found)
                printf("  Таких товаров нет.\n");
}

/*
 * Вывод количества товаров для каждого производителя.
 */
void
print_count_by_producer(PRODUCT products[], int n)
{
        char    producers[MAX_PRODUCTS][MAX_PRODUCER_LEN];
        int     counts[MAX_PRODUCTS];
        int     num_producers = 0;

        /* Подсчёт уникальных производителей */
        for (int i = 0; i < n; i++) {
                int found = 0;

                for (int j = 0; j < num_producers; j++) {
                        if (strcmp(products[i].producer, producers[j]) == 0) {
                                counts[j]++;
                                found = 1;
                                break;
                        }
                }
                if (!found) {
                        strncpy(producers[num_producers],
                                products[i].producer,
                                MAX_PRODUCER_LEN - 1);
                        counts[num_producers] = 1;
                        num_producers++;
                }
        }

        printf("\nКоличество товаров по производителям:\n");
        for (int i = 0; i < num_producers; i++) {
                printf("  %-30s: %d шт.\n", producers[i], counts[i]);
        }
}

/*
 * Вывод товара с максимальной ценой, срок годности которого не истёк.
 */
void
print_max_price_not_expired(PRODUCT products[], int n)
{
        int     max_idx = -1;

        for (int i = 0; i < n; i++) {
                if (!is_expired(&products[i])) {
                        if (max_idx == -1 ||
                            products[i].price > products[max_idx].price) {
                                max_idx = i;
                        }
                }
        }

        printf("\nТовар с максимальной ценой (срок годности не истёк):\n");
        if (max_idx == -1) {
                printf("  Все товары просрочены.\n");
        } else {
                printf("  %s, цена: %.2f, производитель: %s\n",
                        products[max_idx].name,
                        products[max_idx].price,
                        products[max_idx].producer);
        }
}