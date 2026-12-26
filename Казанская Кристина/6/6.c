#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <locale.h>

const double PI = 3.14159265358979323846;
const double TWO_PI = 2.0 * PI;

double ref_sin(double x) { return sin(x); }
double ref_cos(double x) { return cos(x); }
double ref_exp(double x) { return exp(x); }
double ref_ln1p(double x) { return log1p(x); }

double reduce_angle(double x) {
    x = fmod(x, TWO_PI);
    if (x > PI) x -= TWO_PI;
    if (x < -PI) x += TWO_PI;
    return x;
}

double term_sin(double x, int k, double prev) {
    if (k == 0) return x;
    return -prev * x * x / ((2.0 * k) * (2.0 * k + 1.0));
}

double term_cos(double x, int k, double prev) {
    if (k == 0) return 1.0;
    return -prev * x * x / ((2.0 * k - 1.0) * (2.0 * k));
}

double term_exp(double x, int k, double prev) {
    if (k == 0) return 1.0;
    return prev * x / (double)k;
}

double term_ln1p(double x, int k, double prev) {
    if (k == 0) return x;
    return -prev * x * (double)k / ((double)k + 1.0);
}

double term_sin_r(double x, int k, double prev) { return term_sin(reduce_angle(x), k, prev); }
double term_cos_r(double x, int k, double prev) { return term_cos(reduce_angle(x), k, prev); }

double prec_leibniz(double x, int n, double next_term) {
    (void)x; (void)n;
    return fabs(next_term);
}

double prec_exp(double x, int n, double next_term) {
    if (x <= 0) return fabs(next_term);
    double r = x / (double)(n + 1);
    if (r >= 1.0) return fabs(next_term);
    return fabs(next_term) / (1.0 - r);
}

typedef double (*RefFunc)(double);
typedef double (*TermFunc)(double, int, double);
typedef double (*PrecFunc)(double, int, double);

RefFunc  ref_funcs[4] = { ref_sin, ref_cos, ref_exp, ref_ln1p };
TermFunc term_funcs[4] = { term_sin_r, term_cos_r, term_exp, term_ln1p };
PrecFunc prec_funcs[4] = { prec_leibniz, prec_leibniz, prec_exp, prec_leibniz };
const char* func_names[4] = { "sin(x)", "cos(x)", "exp(x)", "ln(1+x)" };

bool x_valid(int f, double x) {
    if (f == 3) return x > -1.0 && x <= 1.0;
    return true;
}

double taylor(int f, double x, double eps, int maxN, int* usedN) {
    TermFunc tf = term_funcs[f];
    PrecFunc pf = prec_funcs[f];
    double sum = 0.0, prev = 0.0;
    int n = 0;
    while (n < maxN) {
        double t = tf(x, n, prev);
        sum += t;
        prev = t;
        n++;
        if (n >= maxN) break;
        double next = tf(x, n, prev);
        if (pf(x, n, next) < eps) break;
    }
    *usedN = n;
    return sum;
}

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void readInt(const char* prompt, int lo, int hi, int* out) {
    while (true) {
        printf("%s", prompt);
        if (scanf("%d", out) != 1) {
            clear_input_buffer();
            printf("Ошибка ввода.\n");
            continue;
        }
        clear_input_buffer();
        if (*out < lo || *out > hi) {
            printf("Значение должно быть от %d до %d.\n", lo, hi);
            continue;
        }
        return;
    }
}

void readDouble(const char* prompt, double* out) {
    while (true) {
        printf("%s", prompt);
        if (scanf("%lf", out) != 1) {
            clear_input_buffer();
            printf("Ошибка ввода.\n");
            continue;
        }
        clear_input_buffer();
        return;
    }
}

int chooseFunction(void) {
    printf("\nДоступные функции:\n");
    for (int i = 0; i < 4; i++) printf("  %d. %s\n", (i + 1), func_names[i]);
    int f;
    readInt("Выбор: ", 1, 4, &f);
    return f - 1;
}

void mode1(void) {
    int f = chooseFunction();
    double x;
    readDouble("Введите x: ", &x);
    double eps;
    while (true) {
        readDouble("Введите точность (>= 0.000001): ", &eps);
        if (eps < 0.000001) { 
            printf("Точность слишком мала.\n"); 
            continue; 
        }
        break;
    }
    int maxN;
    readInt("Введите число слагаемых N (1-1000): ", 1, 1000, &maxN);
    if (!x_valid(f, x)) {
        printf("Ряд Тейлора для %s не сходится в точке %g\n", func_names[f], x);
        return;
    }
    int used = 0;
    double result = taylor(f, x, eps, maxN, &used);
    double ref = ref_funcs[f](x);
    printf("\nЭталонное значение:    %.12g\n", ref);
    printf("Вычисленное значение:   %.12g\n", result);
    printf("Разница:                %.12g\n", fabs(result - ref));
    printf("Использовано слагаемых: %d\n", used);
}

void mode2(void) {
    int f = chooseFunction();
    double x;
    readDouble("Введите x: ", &x);
    int NMax;
    readInt("Введите число экспериментов NMax (1-25): ", 1, 25, &NMax);
    if (!x_valid(f, x)) {
        printf("Ряд Тейлора не сходится в точке %g\n", x);
        return;
    }
    double ref = ref_funcs[f](x);
    printf("\nЭталонное значение: %.12g\n\n", ref);
    printf("%8s%22s%22s\n", "N", "Оценка", "Разница");
    TermFunc tf = term_funcs[f];
    double sum = 0.0, prev = 0.0;
    for (int n = 1; n <= NMax; n++) {
        double t = tf(x, n - 1, prev);
        sum += t;
        prev = t;
        printf("%8d%22.12g%22.12g\n", n, sum, fabs(sum - ref));
    }
}

int main(void) {
    setlocale(LC_ALL, "");
    printf("Программа вычисления функций через ряд Тейлора\n");
    while (true) {
        printf("\nМеню:\n");
        printf("1 - Однократный расчёт\n");
        printf("2 - Серийный эксперимент\n");
        printf("0 - Выход\n");
        int choice;
        readInt("Выбор: ", 0, 2, &choice);
        if (choice == 0) break;
        if (choice == 1) mode1();
        else if (choice == 2) mode2();
    }
    return 0;
}