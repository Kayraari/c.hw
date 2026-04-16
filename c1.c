#include <stdio.h>
#include <stdlib.h>
#define SIZE 250
float myAtof(char *string, char *error);

int main() {
    char input[SIZE];
    char num1[SIZE], num2[SIZE];
    char op;
    int i = 0, j = 0, k = 0;
    char error1 = 0, error2 = 0;

    printf("Enter arithmetic operation:\n");
    fgets(input, SIZE, stdin);

   int len = 0;
    while (input[len] != '\0') len++;
    if (len > 0 && input[len-1] == '\n') input[len-1] = '\0';

    //only a sign if followed by number
    if (input[i] == '+' || input[i] == '-') {
        if (input[i+1] >= '0' && input[i+1] <= '9' || input[i+1] == '.') {
            num1[j++] = input[i++];
        }
    }

    while ((input[i] >= '0' && input[i] <= '9') || input[i] == '.') {
        num1[j++] = input[i++];
    }
    num1[j] = '\0';

    if (input[i] == '+' || input[i] == '-' || input[i] == '*' || input[i] == '/') {
        op = input[i++];
    }

    // If no operator found
    if (op == 0) {
        // Should be end of string
        if (input[i] != '\0') {
            printf("Error has been occurred due to inappropriate input!\n");
            return 0;
        }
        // Just a number: print it
        if (num1[0] == '\0') { num1[0]='0'; num1[1]='\0'; }
        float f1 = myAtof(num1, &error1);
        if (error1) {
            printf("Error has been occurred due to inappropriate input!\n");
            return 0;
        }
        printf("%.2f\n", f1);
        return 0;
    }

    // Leading sign for num2
    if (input[i] == '+' || input[i] == '-') {
        if (input[i+1] >= '0' && input[i+1] <= '9' || input[i+1] == '.') {
            num2[k++] = input[i++];
        }
    }

    // Digits of num2
    while ((input[i] >= '0' && input[i] <= '9') || input[i] == '.') {
        num2[k++] = input[i++];
    }
    num2[k] = '\0';

    // Must be end of string now
    if (input[i] != '\0') {
        printf("Error has been occurred due to inappropriate input!\n");
        return 0;
    }

    // Default empty operands to 0
    if (num1[0] == '\0') { num1[0]='0'; num1[1]='\0'; }
    if (num2[0] == '\0') { num2[0]='0'; num2[1]='\0'; }

    float f1 = myAtof(num1, &error1);
    float f2 = myAtof(num2, &error2);

    if (error1 || error2) {
        printf("Error has been occurred due to inappropriate input!\n");
        return 0;
    }

    float result;

    switch (op) {
        case '+': result = f1 + f2; break;
        case '-': result = f1 - f2; break;
        case '*': result = f1 * f2; break;
        case '/':
            if (f2 == 0) {
                printf("Cannot divided into 0.\n");
                return 0;
            }
            result = f1 / f2;
            break;
        default:
            printf("Error has been occurred due to inappropriate input!\n");
            return 0;
    }

    printf("%.2f %c %.2f = %.2f\n", f1, op, f2, result);

    return 0;
}

    float myAtof(char* string, char* error) {
        float result = 0.0;
        float fraction =0.1;
        int i =0;
        int sign =1;
        int afterDecimal =0;

        *error=0;

        if (string[i] == '+') {
        i++;
        } else if (string[i] == '-') {
        sign = -1;
        i++;
        }
        for (;string[i]!='\0'; i++){
            if(string[i]=='.'){
                if(afterDecimal){
                    *error =1;
                    return 0;
                }
                afterDecimal =1;
            } else if(string[i]>='0'&& string[i]<='9'){
                if(!afterDecimal){
                    result = result*10 + (string[i] -'0');
                } else {
                    result = result + (string[i] -'0') * fraction;
                    fraction *= 0.1;
                }
            } else{
                *error =1;
                return 0;
            }
        }
        return result*sign;
    }
