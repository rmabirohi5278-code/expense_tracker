#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <float.h>
#include <stdlib.h>
#include <time.h>

typedef struct expenses {
    char name[30];
    float amount;
} EXP;

FILE *fp;

// Load all expenses from the file into an array. Returns how many were loaded.
int load_expenses(EXP list[], int max_items) {
    int n = 0;
    char line[100];

    fp = fopen("expense.txt", "r");
    if (fp != NULL) {
        while (n < max_items && fgets(line, sizeof(line), fp) != NULL) {
            if (sscanf(line, "%[^,],%f", list[n].name, &list[n].amount) == 2) {
                n++;
            }
        }
        fclose(fp);
    }
    return n;
}

float calculate_total(EXP list[], int n) {
    float sum = 0;
    for (int i = 0; i < n; i++) {
        sum += list[i].amount;
    }
    return sum;
}

int main() {
    printf("Expense Tracker.\n");

    float salary;
    int stored_month = 0, stored_year = 0;

    time_t t = time(NULL);
    struct tm *now = localtime(&t);
    int current_month = now->tm_mon + 1;
    int current_year = now->tm_year + 1900;

    fp = fopen("salary.txt", "r");
    if (fp != NULL) {
        fscanf(fp, "%f %d %d", &salary, &stored_month, &stored_year);
        fclose(fp);
    }

    if (stored_month != current_month || stored_year != current_year) {
        printf("Enter your salary for this month: ");
        scanf("%f", &salary);
        fp = fopen("salary.txt", "w");
        if (fp != NULL) {
            fprintf(fp, "%f %d %d", salary, current_month, current_year);
            fclose(fp);
        }
    } else {
        printf("Welcome back! Your salary for this month is %.2f\n", salary);
    }

    int choice;

    while (1) {
        printf("\n1. Add new expense\n");
        printf("2. View all expenses\n");
        printf("3. Maximum amount\n");
        printf("4. Minimum amount\n");
        printf("5. Show total expense\n");
        printf("6. Check Balance\n");
        printf("7. Edit expense\n");
        printf("8. Delete expense\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        printf("\n");

        switch (choice) {
            case 1: {
                EXP expen;
                EXP list[100];
                int found = 0;

                printf("Enter the expense name: ");
                getchar();
                fgets(expen.name, sizeof(expen.name), stdin);
                expen.name[strcspn(expen.name, "\n")] = '\0';

                printf("Enter the amount: ");
                scanf("%f", &expen.amount);

                int n = load_expenses(list, 100);

                for (int i = 0; i < n; i++) {
                    if (strcmp(list[i].name, expen.name) == 0) {
                        list[i].amount += expen.amount;
                        found = 1;
                        break;
                    }
                }

                if (!found) {
                    strcpy(list[n].name, expen.name);
                    list[n].amount = expen.amount;
                    n++;
                }

                fp = fopen("expense.txt", "w");
                if (fp != NULL) {
                    for (int i = 0; i < n; i++) {
                        fprintf(fp, "%s,%f\n", list[i].name, list[i].amount);
                    }
                    fclose(fp);
                }

                printf("Expense saved!\n");
                break;
            }

            case 2: {
                EXP list[100];
                int n = load_expenses(list, 100);

                if (n == 0) {
                    printf("No expenses recorded yet.\n");
                } else {
                    for (int i = 0; i < n; i++) {
                        printf("%-20s | %.2f\n", list[i].name, list[i].amount);
                    }
                }
                printf("Total amount spent: %.2f\n", calculate_total(list, n));
                break;
            }

            case 3: {
                EXP list[100];
                int n = load_expenses(list, 100);

                if (n == 0) {
                    printf("No expenses recorded yet.\n");
                } else {
                    float max = list[0].amount;
                    char expen_name[30];
                    strcpy(expen_name, list[0].name);

                    for (int i = 1; i < n; i++) {
                        if (list[i].amount > max) {
                            max = list[i].amount;
                            strcpy(expen_name, list[i].name);
                        }
                    }
                    printf("Maximum amount spent by %s and the amount is %.2f\n", expen_name, max);
                }
                break;
            }

            case 4: {
                EXP list[100];
                int n = load_expenses(list, 100);

                if (n == 0) {
                    printf("No expenses recorded yet.\n");
                } else {
                    float min = list[0].amount;
                    char expen_name[30];
                    strcpy(expen_name, list[0].name);

                    for (int i = 1; i < n; i++) {
                        if (list[i].amount < min) {
                            min = list[i].amount;
                            strcpy(expen_name, list[i].name);
                        }
                    }
                    printf("Minimum amount spent by %s and the amount is %.2f\n", expen_name, min);
                }
                break;
            }

            case 5: {
                EXP list[100];
                int n = load_expenses(list, 100);
                float total = calculate_total(list, n);
                printf("Total amount spent is %.2f\n", total);
                printf("Remaining Amount this month: %.2f\n", salary - total);
                break;
            }

            case 6: {
                EXP list[100];
                int n = load_expenses(list, 100);
                float total = calculate_total(list, n);
                printf("Balance amount: %.2f\n", salary - total);
                break;
            }

            case 7: {
                EXP list[100];
                int n = load_expenses(list, 100);
                char name[30];
                int found = 0;

                if (n == 0) {
                    printf("No expenses recorded yet.\n");
                    break;
                }

                printf("Enter the expense name to edit: ");
                getchar();
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';

                for (int i = 0; i < n; i++) {
                    if (strcmp(list[i].name, name) == 0) {
                        printf("Current amount: %.2f\n", list[i].amount);
                        printf("Enter new amount: ");
                        scanf("%f", &list[i].amount);
                        found = 1;
                        break;
                    }
                }

                if (!found) {
                    printf("Expense not found.\n");
                    break;
                }

                fp = fopen("expense.txt", "w");
                if (fp != NULL) {
                    for (int i = 0; i < n; i++) {
                        fprintf(fp, "%s,%f\n", list[i].name, list[i].amount);
                    }
                    fclose(fp);
                }
                printf("Expense updated!\n");
                break;
            }

            case 8: {
                EXP list[100];
                int n = load_expenses(list, 100);
                char name[30];
                int found = -1;

                if (n == 0) {
                    printf("No expenses recorded yet.\n");
                    break;
                }

                printf("Enter the expense name to delete: ");
                getchar();
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';

                for (int i = 0; i < n; i++) {
                    if (strcmp(list[i].name, name) == 0) {
                        found = i;
                        break;
                    }
                }
                if (found == -1) {
                    printf("Expense not found.\n");
                    break;
                }
                for (int i = found; i < n - 1; i++) {
                    list[i] = list[i + 1];
                }
                n--;

                fp = fopen("expense.txt", "w");
                if (fp != NULL) {
                    for (int i = 0; i < n; i++) {
                        fprintf(fp, "%s,%f\n", list[i].name, list[i].amount);
                    }
                    fclose(fp);
                }
                printf("Expense deleted!\n");
                break;
            }

            case 9:
                exit(1);

            default:
                printf("Invalid Choice.\n");
        }
    }

    return 0;
}
