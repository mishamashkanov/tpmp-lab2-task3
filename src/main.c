/* main.c */

/*
 * Клиент: демонстрирует работу всех функций модуля product.
 * Программа для управления списком продуктов.
 */

#include <stdio.h>
#include "product.h"

int
main(void)
{
        PRODUCT products[MAX_PRODUCTS];
        int     n;

        printf("=== Управление списком продуктов ===\n");

        /* Создание массива продуктов */
        n = create_products(products, MAX_PRODUCTS);

        /* Вывод всех товаров до сортировки */
        printf("\n--- Все товары (до сортировки) ---");
        print_all(products, n);

        /* Сортировка по дате производства */
        sort_by_prod_date(products, n);
        printf("\n--- Все товары (после сортировки по дате пр-ва) ---");
        print_all(products, n);

        /* Товары, срок годности которых истекает через 2 суток (2 дня) */
        print_expiring_soon(products, n, 2);

        /* Количество товаров по производителям */
        print_count_by_producer(products, n);

        /* Товар с максимальной ценой и не истёкшим сроком */
        print_max_price_not_expired(products, n);

        return 0;
}