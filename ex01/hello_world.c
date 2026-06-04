#include <stdio.h>

int main(void) {
    char input[100];

    printf("Hello, World!\n");

    printf("Please enter something: ");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        printf("You entered: %s", input);
    }

    return 0;
}
