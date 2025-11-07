#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>

#define PASSWORD_LENGTH 12
#define GROUPS (PASSWORD_LENGTH / 4)


// Function to copy string to clipboard
void copyToClipboard(const char *text) {
    FILE *pipe = popen("xclip -selection clipboard", "w");
    if (pipe != NULL) {
        if (fputs(text, pipe) == EOF) {
            fprintf(stderr, "Error writing to clipboard\n");
        }
        int status = pclose(pipe);
        if (status == -1) {
            fprintf(stderr, "Error closing pipe\n");
        }
    } else {
        fprintf(stderr, "Error opening pipe to xclip\n");
    }
}

void randomize(){
    srand((unsigned int)time(NULL));
}

int getrandom(int min, int max){
    return (rand() % (max - min + 1)) + min;
}

// Password Char Shuffler by getting random indices and swapping characters
void shufflePassword(char *password) {
    for (int i = 0; i < PASSWORD_LENGTH - 1; i++) {
        int j = getrandom(i, PASSWORD_LENGTH - 1);
        // Swap characters at indices i and j
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }
}

int main() {
    //Password Generator

    const char uppercase[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char lowercase[] = "abcdefghijklmnopqrstuvwxyz";
    const char numbers[] = "0123456789";
    const char symbols[] = "!@#$&_";

    char password[PASSWORD_LENGTH + 1];

    randomize();

    for(int i=0; i < GROUPS; i++){
        password[i] = uppercase[getrandom(0, strlen(uppercase) - 1)];
        }
    for(int i=GROUPS; i < 2 * GROUPS; i++){
        password[i] = lowercase[getrandom(0, strlen(lowercase) - 1)];
    }
    for(int i=2 * GROUPS; i < 3 * GROUPS; i++){
        password[i] = numbers[getrandom(0, strlen(numbers) - 1)];
    }
    for(int i=3 * GROUPS; i < PASSWORD_LENGTH; i++){
        password[i] = symbols[getrandom(0, strlen(symbols) - 1)];
    }
    password[PASSWORD_LENGTH] = '\0';

    shufflePassword(password);

    printf("Generated Password: %s\n", password);

    copyToClipboard(password);
    printf("Password has been copied to clipboard!\n");

    return 0;
}