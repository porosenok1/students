#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>
#include <locale.h>

void generateSecret(int n, char* secret) {
    int digits[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    for (int i = 9; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = digits[i];
        digits[i] = digits[j];
        digits[j] = tmp;
    }
    for (int i = 0; i < n; i++) {
        secret[i] = '0' + digits[i];
    }
    secret[n] = '\0';
}

bool isUniqueDigits(const char* s, int n) {
    if ((int)strlen(s) != n) return false;
    bool used[10] = {false};
    for (int i = 0; i < n; i++) {
        if (s[i] < '0' || s[i] > '9') return false;
        int d = s[i] - '0';
        if (used[d]) return false;
        used[d] = true;
    }
    return true;
}

void countBullsCows(const char* secret, const char* guess, int n, int* bulls, int* cows) {
    *bulls = 0;
    *cows = 0;
    for (int i = 0; i < n; i++) {
        if (guess[i] == secret[i]) {
            (*bulls)++;
        } else {
            for (int j = 0; j < n; j++) {
                if (i != j && guess[i] == secret[j]) {
                    (*cows)++;
                    break;
                }
            }
        }
    }
}

int main(void) {
    setlocale(LC_ALL, "");
    srand((unsigned int)time(NULL));

    int n;
    while (true) {
        printf("Введите длину числа (от 2 до 5): ");
        if (scanf("%d", &n) != 1) {
            while (getchar() != '\n');
            printf("Ошибка ввода.\n");
            continue;
        }
        while (getchar() != '\n');
        if (n >= 2 && n <= 5) break;
        printf("Длина должна быть от 2 до 5.\n");
    }

    char secret[6];
    generateSecret(n, secret);

    char guess[6];
    int attempts = 0;

    printf("Компьютер загадал %d-значное число с неповторяющимися цифрами.\n", n);
    printf("Отгадывайте! Вводите по %d цифр без повторений.\n\n", n);

    while (true) {
        printf("Ваш вариант: ");
        if (scanf("%5s", guess) != 1) {
            while (getchar() != '\n');
            printf("Ошибка ввода.\n");
            continue;
        }
        while (getchar() != '\n');

        if (!isUniqueDigits(guess, n)) {
            printf("Нужно ввести ровно %d цифр без повторений.\n", n);
            continue;
        }

        attempts++;

        int bulls, cows;
        countBullsCows(secret, guess, n, &bulls, &cows);

        printf("Быков: %d, Коров: %d\n", bulls, cows);

        if (bulls == n) {
            printf("Поздравляем! Вы угадали число %s за %d попыток.\n", secret, attempts);
            break;
        }
    }

    return 0;
}