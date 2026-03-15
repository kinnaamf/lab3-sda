#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Date {
    int month;
    int year;
} date;

typedef struct Depozit {
    date conclusionDate;
    char productName[50];
    float price;
    int quantity;
} depozit;

void insertDepozite(depozit *d, int n) {
    printf("Introduceti date despre %d depozite", n);
    for (int i = 0; i < n; i++) {
        printf("\nIntroduceti datele pentru depozitul nr. %d", i + 1);
        printf("\nIntroduceti data incheierii contractului (mm/yyyy): ");
        scanf("%d/%d", &(d + i)->conclusionDate.month, &(d + i)->conclusionDate.year);

        printf("\nIntroduceti denumirea marfei: ");
        scanf("%s", (d + i)->productName);

        printf("\nIntroduceti pretul marfei: ");
        scanf("%f", &(d + i)->price);

        printf("\nIntroduceti cantitatea marfei: ");
        scanf("%d", &(d + i)->quantity);
    }
    system("cls");
}

void displayDepozite(depozit *d, int n) {
    for (int i = 0; i < n; i++) {
        printf("\n\nDatele despre depozitul nr. %d", i + 1);
        printf("\nData incheierii contractului (mm/yyyy): %d/%d", (d + i)->conclusionDate.month, (d + i)->conclusionDate.year);

        printf("\nDenumirea marfei: %s", (d + i)->productName);

        printf("\nPretul marfei: %.2f", (d + i)->price);

        printf("\nCantitatea marfei: %d", (d + i)->quantity);
    }
}

void bSortProductName(depozit d[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (strcmp(d[j].productName, d[j + 1].productName) > 0) {
                depozit temp = d[j];
                d[j] = d[j + 1];
                d[j + 1] = temp;
            }
        }
    }
}

void bSortConclusionDate(depozit d[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (d[j].conclusionDate.year > d[j + 1].conclusionDate.year ||
                (d[j].conclusionDate.year == d[j + 1].conclusionDate.year &&
                 d[j].conclusionDate.month > d[j + 1].conclusionDate.month)) {
                depozit temp = d[j];
                d[j] = d[j + 1];
                d[j + 1] = temp;
            }
        }
    }
}

void sSortProductName(depozit d[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;

        for (int j = i + 1; j < n; j++) {
            if (strcmp((d + j)->productName, (d + minIdx)->productName) < 0) {
                minIdx = j;
            }
        }
        depozit temp = *(d + i);
        *(d + i) = d[minIdx];
        *(d + minIdx) = temp;
    }
}

void sSortConclusionDate(depozit d[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;

        for (int j = i + 1; j < n; j++) {
            if ((d + j)->conclusionDate.year < (d + minIdx)->conclusionDate.year ||
                ((d + j)->conclusionDate.year == (d + minIdx)->conclusionDate.year &&
                 (d + j)->conclusionDate.month < (d + minIdx)->conclusionDate.month)) {
                minIdx = j;
            }
        }
        depozit temp = *(d + i);
        *(d + i) = d[minIdx];
        *(d + minIdx) = temp;
    }
}

void displayUpdatedElement(depozit d[], int idx) {
    printf("\n\nDatele despre depozitul nr. %d", idx + 1);
    printf("\nData incheierii contractului (mm/yyyy): %d/%d", (d + idx)->conclusionDate.month, (d + idx)->conclusionDate.year);

    printf("\nDenumirea marfei: %s", (d + idx)->productName);

    printf("\nPretul marfei: %.2f", (d + idx)->price);

    printf("\nCantitatea marfei: %d", (d + idx)->quantity);
}

void updateElement(depozit d[], int n, int idx) {
    printf("Introduceti ce doriti sa modificati:");
    printf("\n1. Data incheierii contractului");
    printf("\n2. Numele marfei");
    printf("\n3. Pretul marfei");
    printf("\n4. Cantitatea marfei");

    int option = 0;

    scanf("%d", &option);

    switch (option) {
        case 1:
            printf("\nData initiala a incheierii contractului: %d/%d", (d + idx)->conclusionDate.month,
                   (d + idx)->conclusionDate.year);
            printf("\nIntroduceti data modificata (mm/yyyy): ");
            scanf("%d/%d", &(d + idx)->conclusionDate.month, &(d + idx)->conclusionDate.year);
            break;
        case 2:
            printf("\nNumele marfei initial: %s", (d + idx)->productName);
            printf("\nIntroduceti numele marfei modificat: ");
            scanf("%s", (d + idx)->productName);
            break;
        case 3:
            printf("\nPretul marfei initial: %.2f", (d + idx)->price);
            printf("\nPretul marfei modificat: ");
            scanf("%f", &(d + idx)->price);
            break;
        case 4:
            printf("\nCantitatea marfei initial: %d", (d + idx)->quantity);
            printf("\nCantitatea marfei modificata: ");
            scanf("%d", &(d + idx)->quantity);
            break;

        default: break;
    }

    displayUpdatedElement(d, idx);
}

int main() {
    int n;
    int *nPtr = &n;

    printf("Introduceti numarul de depozite: ");
    scanf("%d", nPtr);

    depozit d[*nPtr];
    depozit *dPtr = d;

    insertDepozite(dPtr, *nPtr);

    printf("\n\nBubble sort descendent a denumirii marfei:\n");
    bSortProductName(dPtr, *nPtr);
    displayDepozite(dPtr, *nPtr);

    printf("\n\nBubble sort descendent pentru data inchiderii contractului:\n");
    bSortConclusionDate(dPtr, *nPtr);
    displayDepozite(dPtr, *nPtr);

    printf("\n\nSelection sort ascendent pentru denumirea marfei:\n");
    sSortProductName(dPtr, *nPtr);
    displayDepozite(dPtr, *nPtr);

    printf("\n\nSelection sort ascendent pentru data inchiderii contractului:\n");
    sSortConclusionDate(dPtr, *nPtr);
    displayDepozite(dPtr, *nPtr);

    printf("\n\nIntroduceti indexul depozitului pe care il doriti modifica: ");

    int idx;
    int *idxPtr = &idx;

    scanf("%d", idxPtr);

    updateElement(dPtr, *nPtr, *idxPtr - 1);

    return 0;
}