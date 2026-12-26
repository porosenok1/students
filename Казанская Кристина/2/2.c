#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

void clear_stdin(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void mode1(void) {
    int secret = rand() % 1000 + 1;
    int attempts = 0;
    int guess;

    printf("Компьютер загадал число от 1 до 1000. Угадайте его.\n");

    while (1) {
        printf("Ваш вариант: ");
        if (scanf("%d", &guess) != 1) {
            clear_stdin();
            printf("Введите число.\n");
            continue;
        }
        clear_stdin();

        attempts++;

        if (guess < secret) {
            printf("Загаданное число больше.\n");
        }
        else if (guess > secret) {
            printf("Загаданное число меньше.\n");
        }
        else {
            printf("Угадали! Число попыток: %d\n", attempts);
            break;
        }
    }
}

void mode2(void) {
    int low = 1, high = 1000;
    int attempts = 0;
    int guess;
    char ans;

    printf("Загадайте число от 1 до 1000 (не вводите его).\n");
    printf("Компьютер будет угадывать. Отвечайте >, < или =.\n");

    while (low <= high) {
        guess = (low + high) / 2;
        attempts++;

        printf("Компьютер предполагает: %d\n", guess);
        printf("Ваш ответ (>, <, =): ");

        if (scanf(" %c", &ans) != 1) {
            clear_stdin();
            printf("Неверный ввод. Введите >, < или =.\n");
            attempts--;
            continue;
        }
        clear_stdin();

        if (ans == '=') {
            printf("Компьютер угадал! Число попыток: %d\n", attempts);
            return;
        }
        else if (ans == '>') {
            low = guess + 1;
        }
        else if (ans == '<') {
            high = guess - 1;
        }
        else {
            printf("Неверный ввод. Введите >, < или =.\n");
            attempts--;
        }
    }

    printf("Вы допустили ошибку в ответах, число не угадано.\n");
}

int main(void) {
    int choice;
    
    setlocale(LC_ALL, "");
    srand((unsigned int)time(NULL));

    while (1) {
        printf("\nМеню:\n");
        printf("1 - Компьютер загадывает число\n");
        printf("2 - Вы загадываете число\n");
        printf("0 - Выход\n");
        printf("Выбор: ");

        if (scanf("%d", &choice) != 1) {
            clear_stdin();
            continue;
        }
        clear_stdin();

        if (choice == 1) {
            mode1();
        }
        else if (choice == 2) {
            mode2();
        }
        else if (choice == 0) {
            break;
        }
        else {
            printf("Неверный выбор.\n");
        }
    }

    return 0;
}