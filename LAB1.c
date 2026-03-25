#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

// List of keywords
char *keywords[] = {
    "int", "float", "char", "if", "else", "while", "for", "return", "void"
};

int isKeyword(char *word) {
    for (int i = 0; i < 9; i++) {
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    }
    return 0;
}

int main() {
    char input[MAX], word[MAX];
    int i = 0, j = 0;

    printf("Enter a statement:\n");
    fgets(input, MAX, stdin);

    while (input[i] != '\0') {

        // पहचान identifiers & keywords
        if (isalpha(input[i]) || input[i] == '_') {
            j = 0;
            while (isalnum(input[i]) || input[i] == '_') {
                word[j++] = input[i++];
            }
            word[j] = '\0';

            if (isKeyword(word))
                printf("Keyword: %s\n", word);
            else
                printf("Identifier: %s\n", word);
        }

        // पहचान numbers
        else if (isdigit(input[i])) {
            j = 0;
            while (isdigit(input[i]) || input[i] == '.') {
                word[j++] = input[i++];
            }
            word[j] = '\0';
            printf("Number: %s\n", word);
        }

        // पहचान operators
        else if (strchr("+-*/=<>!", input[i])) {
            char op[3];
            op[0] = input[i];
            op[1] = '\0';

            // check for double operators
            if ((input[i] == '=' || input[i] == '!' || input[i] == '<' || input[i] == '>') 
                && input[i+1] == '=') {
                op[1] = '=';
                op[2] = '\0';
                i++;
            }

            printf("Operator: %s\n", op);
            i++;
        }

        else {
            i++; // ignore other characters
        }
    }

    return 0;
}