#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <locale.h>

#define MAX_PRODUCTS 20
#define MAX_CART 100
#define BARCODE_LEN 4
#define NAME_LEN 64

typedef struct {
    char barcode[BARCODE_LEN + 1];
    char name[NAME_LEN];
    int price;
    int discount;
} Product;

typedef struct {
    char barcode[BARCODE_LEN + 1];
    int quantity;
} CartItem;

Product products[MAX_PRODUCTS];
int productsCount = 0;

CartItem cart[MAX_CART];
int cartCount = 0;

int lastScanned = -1;

void initProducts(void) {
    strcpy(products[productsCount].barcode, "1001");
    strcpy(products[productsCount].name, "Хлеб");
    products[productsCount].price = 45;
    products[productsCount].discount = 10;
    productsCount++;

    strcpy(products[productsCount].barcode, "1002");
    strcpy(products[productsCount].name, "Молоко");
    products[productsCount].price = 80;
    products[productsCount].discount = 5;
    productsCount++;

    strcpy(products[productsCount].barcode, "1003");
    strcpy(products[productsCount].name, "Сыр");
    products[productsCount].price = 250;
    products[productsCount].discount = 15;
    productsCount++;

    strcpy(products[productsCount].barcode, "1004");
    strcpy(products[productsCount].name, "Яблоки");
    products[productsCount].price = 120;
    products[productsCount].discount = 20;
    productsCount++;

    strcpy(products[productsCount].barcode, "1005");
    strcpy(products[productsCount].name, "Масло");
    products[productsCount].price = 150;
    products[productsCount].discount = 8;
    productsCount++;

    strcpy(products[productsCount].barcode, "1006");
    strcpy(products[productsCount].name, "Сахар");
    products[productsCount].price = 70;
    products[productsCount].discount = 3;
    productsCount++;

    strcpy(products[productsCount].barcode, "1007");
    strcpy(products[productsCount].name, "Мука");
    products[productsCount].price = 60;
    products[productsCount].discount = 12;
    productsCount++;

    strcpy(products[productsCount].barcode, "1008");
    strcpy(products[productsCount].name, "Рис");
    products[productsCount].price = 95;
    products[productsCount].discount = 7;
    productsCount++;
}

int findProductByBarcode(const char* barcode) {
    for (int i = 0; i < productsCount; i++) {
        if (strcmp(products[i].barcode, barcode) == 0) return i;
    }
    return -1;
}

bool isValidBarcode(const char* s) {
    if (strlen(s) != BARCODE_LEN) return false;
    for (int i = 0; i < BARCODE_LEN; i++) {
        if (s[i] < '0' || s[i] > '9') return false;
    }
    return true;
}

void clearLine(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void scanProduct(void) {
    char code[BARCODE_LEN + 1];
    printf("Введите штрих-код (%d цифр): ", BARCODE_LEN);
    if (scanf("%5s", code) != 1) {
        clearLine();
        printf("Ошибка ввода.\n");
        return;
    }
    clearLine();

    if (!isValidBarcode(code)) {
        printf("Некорректный штрих-код.\n");
        return;
    }

    int idx = findProductByBarcode(code);
    if (idx < 0) {
        printf("Товар с таким штрих-кодом не найден.\n");
        lastScanned = -1;
        return;
    }

    lastScanned = idx;
    printf("Товар отсканирован.\n");
}

void showScanned(void) {
    if (lastScanned < 0) {
        printf("Нет отсканированного товара.\n");
        return;
    }
    Product* p = &products[lastScanned];
    printf("Штрих-код: %s\n", p->barcode);
    printf("Наименование: %s\n", p->name);
    printf("Цена за единицу: %d руб.\n", p->price);
    printf("Скидка: %d%%\n", p->discount);
}

void addToCart(void) {
    if (lastScanned < 0) {
        printf("Сначала отсканируйте товар.\n");
        return;
    }

    if (cartCount >= MAX_CART) {
        printf("Корзина переполнена.\n");
        return;
    }

    const char* code = products[lastScanned].barcode;

    for (int i = 0; i < cartCount; i++) {
        if (strcmp(cart[i].barcode, code) == 0) {
            cart[i].quantity++;
            printf("Товар \"%s\" добавлен в чек. Количество: %d\n",
                   products[lastScanned].name, cart[i].quantity);
            return;
        }
    }

    strcpy(cart[cartCount].barcode, code);
    cart[cartCount].quantity = 1;
    cartCount++;
    printf("Товар \"%s\" добавлен в чек. Количество: 1\n",
           products[lastScanned].name);
}

void printReceipt(void) {
    if (cartCount == 0) {
        printf("Чек пуст.\n");
        return;
    }

    int totalSum = 0;
    int totalDiscount = 0;

    printf("\n========================================\n");
    printf("              КАССОВЫЙ ЧЕК\n");
    printf("========================================\n");
    printf("%-15s %-12s %5s %10s\n", "Наименование", "Цена", "Кол-во", "Сумма");
    printf("----------------------------------------\n");

    for (int i = 0; i < cartCount; i++) {
        int idx = findProductByBarcode(cart[i].barcode);
        if (idx < 0) continue;
        Product* p = &products[idx];
        int sum = p->price * cart[i].quantity;
        int disc = sum * p->discount / 100;
        totalSum += sum;
        totalDiscount += disc;

        printf("%-15s %8d руб. %5d %8d руб.\n",
               p->name, p->price, cart[i].quantity, sum);
        printf("  Скидка %d%%: -%d руб.\n", p->discount, disc);
    }

    int total = totalSum - totalDiscount;

    printf("----------------------------------------\n");
    printf("Общая стоимость:      %d руб.\n", totalSum);
    printf("Суммарная скидка:     %d руб.\n", totalDiscount);
    printf("Итого к оплате:       %d руб.\n", total);
    printf("========================================\n\n");
}

void calculateTotal(void) {
    if (cartCount == 0) {
        printf("Чек пуст.\n");
        return;
    }

    int totalSum = 0;
    int totalDiscount = 0;

    for (int i = 0; i < cartCount; i++) {
        int idx = findProductByBarcode(cart[i].barcode);
        if (idx < 0) continue;
        Product* p = &products[idx];
        int sum = p->price * cart[i].quantity;
        int disc = sum * p->discount / 100;
        totalSum += sum;
        totalDiscount += disc;
    }

    int total = totalSum - totalDiscount;

    printf("\nРасчёт итоговой суммы:\n");
    printf("Общая стоимость:  %d руб.\n", totalSum);
    printf("Суммарная скидка: %d руб.\n", totalDiscount);
    printf("Итого к оплате:   %d руб.\n\n", total);
}

int main(void) {
    setlocale(LC_ALL, "");
    initProducts();

    int choice;
    while (1) {
        printf("Меню:\n");
        printf("1 - Сканировать товар\n");
        printf("2 - Показать отсканированный товар\n");
        printf("3 - Добавить товар в чек\n");
        printf("4 - Сформировать чек\n");
        printf("5 - Рассчитать итоговую сумму\n");
        printf("0 - Выход\n");
        printf("Выбор: ");

        if (scanf("%d", &choice) != 1) {
            clearLine();
            printf("Ошибка ввода.\n");
            continue;
        }
        clearLine();

        switch (choice) {
            case 1: scanProduct(); break;
            case 2: showScanned(); break;
            case 3: addToCart(); break;
            case 4: printReceipt(); break;
            case 5: calculateTotal(); break;
            case 0: return 0;
            default: printf("Неверный выбор.\n"); break;
        }
    }
}