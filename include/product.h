/* product.h */

#ifndef PRODUCT_H
#define PRODUCT_H

/*
 * Заголовочный файл для модуля работы со структурой PRODUCT.
 * Содержит определение структуры и объявления функций.
 */

#define MAX_PRODUCTS 20
#define MAX_NAME_LEN 100
#define MAX_PRODUCER_LEN 100

/* Структура даты */
typedef struct {
        int     day;
        int     month;
        int     year;
} Date;

/* Структура продукта */
typedef struct {
        char    name[MAX_NAME_LEN];     /* наименование */
        double  price;                  /* цена */
        Date    prod_date;              /* дата производства */
        int     shelf_days;            /* срок годности (дней с даты производства) */
        int     quantity;              /* количество */
        char    producer[MAX_PRODUCER_LEN]; /* производитель */
} PRODUCT;

/* Объявления функций */
int     create_products(PRODUCT products[], int max);
void    sort_by_prod_date(PRODUCT products[], int n);
void    print_expiring_soon(PRODUCT products[], int n, int days);
void    print_count_by_producer(PRODUCT products[], int n);
void    print_max_price_not_expired(PRODUCT products[], int n);
void    print_all(PRODUCT products[], int n);
int     date_to_days(Date d);
Date    today_date(void);
int     is_expired(PRODUCT *p);
int     days_until_expiry(PRODUCT *p);

#endif /* PRODUCT_H */