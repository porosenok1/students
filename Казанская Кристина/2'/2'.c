#include <stdio.h>
#include <locale.h>

int isEnglishLetter(int c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

int isRussianLetter(int c) {
    unsigned char uc = (unsigned char)c;
    return uc >= 0x80;
}

int isLetter(int c) {
    return isEnglishLetter(c) || isRussianLetter(c);
}

int isDigit(int c) {
    return c >= '0' && c <= '9';
}

int isSeparator(int c) {
    return c == ' ' || c == '\t';
}

int main(void) {
    setlocale(LC_ALL, "");
    int words = 0;
    int numbers = 0;
    int state = 0;

    int c;
    while ((c = getchar()) != EOF && c != '\n') {
        if (isLetter(c)) {
            if (state != 1) {
                words++;
                state = 1;
            }
        }
        else if (isDigit(c)) {
            if (state != 2) {
                numbers++;
                state = 2;
            }
        }
        else if (isSeparator(c)) {
            state = 0;
        }
        else {
            state = 0;
        }
    }

    printf("Слов: %d\n", words);
    printf("Чисел: %d\n", numbers);

    return 0;
}