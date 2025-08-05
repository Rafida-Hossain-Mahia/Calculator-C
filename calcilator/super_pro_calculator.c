#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define HISTORY_SIZE 20
#define PI 3.14159265358979323846
#define E 2.71828182845904523536

// Function prototypes
long long factorial(int n);
void clearScreen();
void printHistory(char history[HISTORY_SIZE][100], int count);
void saveHistoryToFile(char history[HISTORY_SIZE][100], int count);
void loadHistoryFromFile(char history[HISTORY_SIZE][100], int *count);
void unitConversion();
void scientificConstants();

long long factorial(int n) {
    if (n < 0) return -1;
    if (n == 0 || n == 1) return 1;
    return n * factorial(n - 1);
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void printHistory(char history[HISTORY_SIZE][100], int count) {
    printf("\n--- Calculation History ---\n");
    int start = count < HISTORY_SIZE ? 0 : count % HISTORY_SIZE;
    int total = count < HISTORY_SIZE ? count : HISTORY_SIZE;
    for (int i = 0; i < total; i++) {
        printf("%d: %s\n", i + 1, history[(start + i) % HISTORY_SIZE]);
    }
    printf("--------------------------\n");
}

void saveHistoryToFile(char history[HISTORY_SIZE][100], int count) {
    FILE *file = fopen("calc_history.txt", "w");
    if (!file) {
        printf("Error saving history!\n");
        return;
    }
    int start = count < HISTORY_SIZE ? 0 : count % HISTORY_SIZE;
    int total = count < HISTORY_SIZE ? count : HISTORY_SIZE;
    for (int i = 0; i < total; i++) {
        fprintf(file, "%s\n", history[(start + i) % HISTORY_SIZE]);
    }
    fclose(file);
    printf("History saved to calc_history.txt\n");
}

void loadHistoryFromFile(char history[HISTORY_SIZE][100], int *count) {
    FILE *file = fopen("calc_history.txt", "r");
    if (!file) {
        printf("No history file found.\n");
        return;
    }
    char line[100];
    *count = 0;
    while (fgets(line, sizeof(line), file) && *count < HISTORY_SIZE) {
        line[strcspn(line, "\n")] = 0; // Remove newline
        strcpy(history[*count], line);
        (*count)++;
    }
    fclose(file);
    printf("History loaded from calc_history.txt\n");
}

void unitConversion() {
    int choice;
    double value, result;
    printf("\n--- Unit Conversion ---\n");
    printf("1. Celsius to Fahrenheit\n");
    printf("2. Fahrenheit to Celsius\n");
    printf("3. Meters to Feet\n");
    printf("4. Feet to Meters\n");
    printf("5. Kilograms to Pounds\n");
    printf("6. Pounds to Kilograms\n");
    printf("0. Back\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    switch(choice) {
        case 1:
            printf("Enter Celsius: ");
            scanf("%lf", &value);
            result = value * 9/5 + 32;
            printf("Result: %.2lf F\n", result);
            break;
        case 2:
            printf("Enter Fahrenheit: ");
            scanf("%lf", &value);
            result = (value - 32) * 5/9;
            printf("Result: %.2lf C\n", result);
            break;
        case 3:
            printf("Enter Meters: ");
            scanf("%lf", &value);
            result = value * 3.28084;
            printf("Result: %.2lf ft\n", result);
            break;
        case 4:
            printf("Enter Feet: ");
            scanf("%lf", &value);
            result = value / 3.28084;
            printf("Result: %.2lf m\n", result);
            break;
        case 5:
            printf("Enter Kilograms: ");
            scanf("%lf", &value);
            result = value * 2.20462;
            printf("Result: %.2lf lbs\n", result);
            break;
        case 6:
            printf("Enter Pounds: ");
            scanf("%lf", &value);
            result = value / 2.20462;
            printf("Result: %.2lf kg\n", result);
            break;
        case 0:
            break;
        default:
            printf("Invalid choice!\n");
    }
}

void scientificConstants() {
    printf("\n--- Scientific Constants ---\n");
    printf("Pi (π) = %.15lf\n", PI);
    printf("Euler's number (e) = %.15lf\n", E);
    printf("Speed of light (c) = 299792458 m/s\n");
    printf("Avogadro's number = 6.02214076e23\n");
    printf("Planck's constant = 6.62607015e-34 J·s\n");
}

int main() {
    int choice, historyCount = 0;
    double num1, num2, result, memory = 0.0;
    int intNum, intNum2;
    char history[HISTORY_SIZE][100];
    char temp[100];

    // Try to load history from file
    loadHistoryFromFile(history, &historyCount);

    do {
        printf("\n--- Super Pro Calculator ---\n");
        printf("1. Addition\n");
        printf("2. Subtraction\n");
        printf("3. Multiplication\n");
        printf("4. Division\n");
        printf("5. Power (x^y)\n");
        printf("6. Square Root\n");
        printf("7. Modulus\n");
        printf("8. Factorial\n");
        printf("9. Sine\n");
        printf("10. Cosine\n");
        printf("11. Tangent\n");
        printf("12. Arcsin\n");
        printf("13. Arccos\n");
        printf("14. Arctan\n");
        printf("15. Sinh\n");
        printf("16. Cosh\n");
        printf("17. Tanh\n");
        printf("18. Logarithm (base 10)\n");
        printf("19. Natural Logarithm (ln)\n");
        printf("20. Unit Conversion\n");
        printf("21. Scientific Constants\n");
        printf("22. Show Calculation History\n");
        printf("23. Save History to File\n");
        printf("24. Memory Store (MS)\n");
        printf("25. Memory Recall (MR)\n");
        printf("26. Memory Add (M+)\n");
        printf("27. Memory Clear (MC)\n");
        printf("28. Clear Screen\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            while(getchar() != '\n');
            continue;
        }

        switch(choice) {
            case 1:
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &num1, &num2) != 2) {
                    printf("Invalid input!\n");
                    while(getchar() != '\n');
                    break;
                }
                result = num1 + num2;
                printf("Result: %.8lf\n", result);
                snprintf(temp, sizeof(temp), "%.8lf + %.8lf = %.8lf", num1, num2, result);
                strcpy(history[historyCount % HISTORY_SIZE], temp);
                historyCount++;
                break;
            case 2:
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &num1, &num2) != 2) {
                    printf("Invalid input!\n");
                    while(getchar() != '\n');
                    break;
                }
                result = num1 - num2;
                printf("Result: %.8lf\n", result);
                snprintf(temp, sizeof(temp), "%.8lf - %.8lf = %.8lf", num1, num2, result);
                strcpy(history[historyCount % HISTORY_SIZE], temp);
                historyCount++;
                break;
            case 3:
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &num1, &num2) != 2) {
                    printf("Invalid input!\n");
                    while(getchar() != '\n');
                    break;
                }
                result = num1 * num2;
                printf("Result: %.8lf\n", result);
                snprintf(temp, sizeof(temp), "%.8lf * %.8lf = %.8lf", num1, num2, result);
                strcpy(history[historyCount % HISTORY_SIZE], temp);
                historyCount++;
                break;
            case 4:
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &num1, &num2) != 2) {
                    printf("Invalid input!\n");
                    while(getchar() != '\n');
                    break;
                }
                if(num2 != 0) {
                    result = num1 / num2;
                    printf("Result: %.8lf\n", result);
                    snprintf(temp, sizeof(temp), "%.8lf / %.8lf = %.8lf", num1, num2, result);
                } else {
                    printf("Error! Division by zero.\n");
                    snprintf(temp, sizeof(temp), "%.8lf / %.8lf = Error (div by zero)", num1, num2);
                }
                strcpy(history[historyCount % HISTORY_SIZE], temp);
                historyCount++;
                break;
            case 5:
                printf("Enter base and exponent: ");
                if (scanf("%lf %lf", &num1, &num2) != 2) {
                    printf("Invalid input!\n");
                    while(getchar() != '\n');
                    break;
                }
                result = pow(num1, num2);
                printf("Result: %.8lf\n", result);
                snprintf(temp, sizeof(temp), "%.8lf ^ %.8lf = %.8lf", num1, num2, result);
                strcpy(history[historyCount % HISTORY_SIZE], temp);
                historyCount++;
                break;
            case 6:
                printf("Enter a number: ");
                if (scanf("%lf", &num1) != 1) {
                    printf("Invalid input!\n");
                    while(getchar() != '\n');
                    break;
                }
                if(num1 >= 0) {
                    result = sqrt(num1);
                    printf("Result: %.8lf\n", result);
                    snprintf(temp, sizeof(temp), "sqrt(%.8lf) = %.8lf", num1, result);
                } else {
                    printf("Error! Square root of negative number.\n");
                    snprintf(temp, sizeof(temp), "sqrt(%.8lf) = Error", num1);
                }
                strcpy(history[historyCount % HISTORY_SIZE], temp);
                historyCount++;
                break;
            case 7:
                printf("Enter two integers: ");
                if (scanf("%d %d", &intNum, &intNum2) != 2) {
                    printf("Invalid input!\n");
                    while(getchar() != '\n');
                    break;
                }
                if(intNum2 != 0) {
                    result = intNum % intNum2;
                    printf("Result: %d\n", (int)result);
                    snprintf(temp, sizeof(temp), "%d %% %d = %d", intNum, intNum2, (int)result);
                } else {
                    printf("Error! Modulus by zero.\n");
                    snprintf(temp, sizeof(temp), "%d %% %d = Error", intNum, intNum2);
                }
                strcpy(history[historyCount % HISTORY_SIZE], temp);
                historyCount++;
                break;
            case 8:
                printf("Enter an integer: ");
                if (scanf("%d", &intNum) != 1) {
                    printf("Invalid input!\n");
                    while(getchar() != '\n');
                    break;
                }
                if(intNum < 0) {
                    printf("Error! Factorial of negative number.\n");
                    snprintf(temp, sizeof(temp), "%d! = Error", intNum);
                } else {
                    long long fact = factorial(intNum);
                    printf("Result: %lld\n", fact);
                    snprintf(temp, sizeof(temp), "%d! = %lld", intNum, fact);
                }
                strcpy(history[historyCount % HISTORY_SIZE], temp);
                historyCount++;
                break;
            case 9:
                printf("Enter angle in degrees: ");
                if (scanf("%lf", &num1) != 1) {
                    printf("Invalid input!\n");
                    while(getchar() != '\n');
                    break;
                }
                result = sin(num1 * PI / 180);
                printf("Result: %.8lf\n", result);
                snprintf(temp, sizeof(temp), "sin(%.8lf) = %.8lf", num1, result);
                strcpy(history[historyCount % HISTORY_SIZE], temp);
                historyCount++;
                break;
            case 10:
                printf("Enter angle in degrees: ");
                if (scanf("%lf", &num1) != 1) {
                    printf("Invalid input!\n");
                    while(getchar() != '\n');
                    break;
                }
                result = cos(num1 * PI / 180);
                printf("Result: %.8lf\n", result);
                snprintf(temp, sizeof(temp), "cos(%.8lf) = %.8lf", num1, result);
                strcpy(history[historyCount % HISTORY_SIZE], temp);
                historyCount++;
                break;
            case 11:
                printf("Enter angle in degrees: ");
                if (scanf("%lf", &num1) != 1) {
                    printf("Invalid input!\n");
                    while(getchar() != '\n');
                    break;
                }
                result = tan(num1 * PI / 180);
                printf("Result: %.8lf\n", result);
                snprintf(temp, sizeof(temp), "tan(%.8lf) = %.8lf", num1, result);
                strcpy(history[historyCount % HISTORY_SIZE], temp);
                historyCount++;
                break;
            case 12:
                printf("Enter value (between -1 and 1): ");
                if (scanf("%lf", &num1) != 1 || num1 < -1 || num1 > 1) {
                    printf("Invalid input! Value must be between -1 and 1.\n");
                    while(getchar() != '\n');
                    break;
                }
                result = asin(num1) * 180 / PI;
                printf("Result: %.8lf degrees\n", result);
                snprintf(temp, sizeof(temp), "arcsin(%.8lf) = %.8lf deg", num1, result);
                strcpy(history[historyCount % HISTORY_SIZE], temp);
                historyCount++;
                break;
            case 13:
                printf("Enter value (between -1 and 1): ");
                if (scanf("%lf", &num1) != 1 || num1 < -1 || num1 > 1) {
                    printf("Invalid input! Value must be between -1 and 1.\n");
                    while(getchar() != '\n');
                    break;
                }
                result = acos(num1) * 180 / PI;
                printf("Result: %.8lf degrees\n", result);
                snprintf(temp, sizeof(temp), "arccos(%.8lf) = %.8lf deg", num1, result);
                strcpy(history[historyCount % HISTORY_SIZE], temp);
                historyCount++;
                break;
            case 14:
                printf("Enter value: ");
                if (scanf("%lf", &num1) != 1) {
                    printf("Invalid input!\n");
                    while(getchar() != '\n');
                    break;
                }
                result = atan(num1) * 180 / PI;
                printf("Result: %.8lf degrees\n", result);
                snprintf(temp, sizeof(temp), "arctan(%.8lf) = %.8lf deg", num1, result);
                strcpy(history[historyCount % HISTORY_SIZE], temp);
                historyCount++;
                break;
            case 15:
                printf("Enter value: ");
                if (scanf("%lf", &num1) != 1) {
                    printf("Invalid input!\n");
                    while(getchar() != '\n');
                    break;
                }
                result = sinh(num1);
                printf("Result: %.8lf\n", result);
                snprintf(temp, sizeof(temp), "sinh(%.8lf) = %.8lf", num1, result);
                strcpy(history[historyCount % HISTORY_SIZE], temp);
                historyCount++;
                break;
            case 16:
                printf("Enter value: ");
                if (scanf("%lf", &num1) != 1) {
                    printf("Invalid input!\n");
                    while(getchar() != '\n');
                    break;
                }
                result = cosh(num1);
                printf("Result: %.8lf\n", result);
                snprintf(temp, sizeof(temp), "cosh(%.8lf) = %.8lf", num1, result);
                strcpy(history[historyCount % HISTORY_SIZE], temp);
                historyCount++;
                break;
            case 17:
                printf("Enter value: ");
                if (scanf("%lf", &num1) != 1) {
                    printf("Invalid input!\n");
                    while(getchar() != '\n');
                    break;
                }
                result = tanh(num1);
                printf("Result: %.8lf\n", result);
                snprintf(temp, sizeof(temp), "tanh(%.8lf) = %.8lf", num1, result);
                strcpy(history[historyCount % HISTORY_SIZE], temp);
                historyCount++;
                break;
            case 18:
                printf("Enter a number: ");
                if (scanf("%lf", &num1) != 1) {
                    printf("Invalid input!\n");
                    while(getchar() != '\n');
                    break;
                }
                if(num1 > 0) {
                    result = log10(num1);
                    printf("Result: %.8lf\n", result);
                    snprintf(temp, sizeof(temp), "log10(%.8lf) = %.8lf", num1, result);
                } else {
                    printf("Error! Logarithm of non-positive number.\n");
                    snprintf(temp, sizeof(temp), "log10(%.8lf) = Error", num1);
                }
                strcpy(history[historyCount % HISTORY_SIZE], temp);
                historyCount++;
                break;
            case 19:
                printf("Enter a number: ");
                if (scanf("%lf", &num1) != 1) {
                    printf("Invalid input!\n");
                    while(getchar() != '\n');
                    break;
                }
                if(num1 > 0) {
                    result = log(num1);
                    printf("Result: %.8lf\n", result);
                    snprintf(temp, sizeof(temp), "ln(%.8lf) = %.8lf", num1, result);
                } else {
                    printf("Error! Logarithm of non-positive number.\n");
                    snprintf(temp, sizeof(temp), "ln(%.8lf) = Error", num1);
                }
                strcpy(history[historyCount % HISTORY_SIZE], temp);
                historyCount++;
                break;
            case 20:
                unitConversion();
                break;
            case 21:
                scientificConstants();
                break;
            case 22:
                printHistory(history, historyCount);
                break;
            case 23:
                saveHistoryToFile(history, historyCount);
                break;
            case 24:
                printf("Enter a value to store in memory: ");
                if (scanf("%lf", &memory) != 1) {
                    printf("Invalid input!\n");
                    while(getchar() != '\n');
                    break;
                }
                printf("Value stored in memory.\n");
                break;
            case 25:
                printf("Memory Recall: %.8lf\n", memory);
                break;
            case 26:
                printf("Enter a value to add to memory: ");
                if (scanf("%lf", &num1) != 1) {
                    printf("Invalid input!\n");
                    while(getchar() != '\n');
                    break;
                }
                memory += num1;
                printf("Memory updated: %.8lf\n", memory);
                break;
            case 27:
                memory = 0.0;
                printf("Memory cleared.\n");
                break;
            case 28:
                clearScreen();
                break;
            case 0:
                printf("Exiting calculator. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }
    } while(choice != 0);

    return 0;
}
