#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include <locale.h>

bool canMove(const char* p, int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);

    if (strcmp(p, "король") == 0) return (dx > dy ? dx : dy) == 1;
    if (strcmp(p, "ферзь") == 0) return dx == 0 || dy == 0 || dx == dy;
    if (strcmp(p, "ладья") == 0) return dx == 0 || dy == 0;
    if (strcmp(p, "слон") == 0) return dx == dy;
    if (strcmp(p, "конь") == 0) return (dx == 2 && dy == 1) || (dx == 1 && dy == 2);

    return false;
}

const char* canon(const char* p) {
    if (strcmp(p, "king") == 0 || strcmp(p, "король") == 0) return "король";
    if (strcmp(p, "queen") == 0 || strcmp(p, "ферзь") == 0) return "ферзь";
    if (strcmp(p, "rook") == 0 || strcmp(p, "ладья") == 0) return "ладья";
    if (strcmp(p, "bishop") == 0 || strcmp(p, "слон") == 0) return "слон";
    if (strcmp(p, "knight") == 0 || strcmp(p, "конь") == 0) return "конь";
    return p;
}

bool parseCell(const char* s, int* x, int* y) {
    if (strlen(s) != 2) return false;

    char c = s[0];
    char r = s[1];

    if (c < 'a' || c > 'h' || r < '1' || r > '8') return false;

    *x = c - 'a';
    *y = r - '1';
    return true;
}

int main(void) {
    setlocale(LC_ALL, "");
    char c1[32], c2[32], piece[32];

    if (scanf("%31s %31s %31s", c1, c2, piece) != 3) return 1;

    int x1, y1, x2, y2;

    if (!parseCell(c1, &x1, &y1) || !parseCell(c2, &x2, &y2)) return 1;

    const char* canon_piece = canon(piece);

    const char* names[] = { "король", "ферзь", "ладья", "слон", "конь" };
    int names_count = 5;

    if (canMove(canon_piece, x1, y1, x2, y2)) {
        printf("Да\n");
        return 0;
    }

    printf("Нет\n");

    const char* other[5];
    int other_count = 0;

    for (int i = 0; i < names_count; i++) {
        if (strcmp(names[i], canon_piece) != 0 && canMove(names[i], x1, y1, x2, y2)) {
            other[other_count++] = names[i];
        }
    }

    if (other_count == 0) {
        printf("Ни одна из остальных фигур не может.\n");
    }
    else {
        printf("Могут: ");
        for (int i = 0; i < other_count; i++) {
            printf("%s ", other[i]);
        }
        printf("\n");
    }

    return 0;
}