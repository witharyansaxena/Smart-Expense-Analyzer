#include <stdio.h>
#include <string.h>

int main() {
    FILE *fp;
    FILE *out;

    char type[20];
    double amount;

    double total_income = 0;
    double total_expense = 0;
    double balance = 0;

    fp = fopen("data.txt", "r");

    if (fp == NULL) {
        out = fopen("result.txt", "w");
        if (out != NULL) {
            fprintf(out, "Data file not found.\n");
            fclose(out);
        }
        return 1;
    }

    while (fscanf(fp, "%19s %lf", type, &amount) == 2) {
        if (strcmp(type, "income") == 0) {
            total_income += amount;
        }
        else if (strcmp(type, "expense") == 0) {
            total_expense += amount;
        }
    }

    fclose(fp);

    balance = total_income - total_expense;

    out = fopen("result.txt", "w");

    if (out == NULL) {
        return 1;
    }

    fprintf(out, "Total Income: %.2f\n", total_income);
    fprintf(out, "Total Expense: %.2f\n", total_expense);
    fprintf(out, "Remaining Balance: %.2f\n", balance);

    if (total_expense > total_income) {
        fprintf(out, "Status: Overspending Detected\n");
    }
    else {
        fprintf(out, "Status: Within Budget\n");
    }

    fclose(out);

    return 0;
}
