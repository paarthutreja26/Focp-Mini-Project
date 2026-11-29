#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_ATTEMPTS 6

// Function declarations
void displayWord(char word[], char guessed[]);
int checkGuess(char word[], char guess);
int isWordComplete(char word[], char guessed[]);
void displayGuessedLetters(char guessed[]);
void playGame();

int main() {
    int choice;

    srand(time(NULL));

    printf("=================================\n");
    printf("       WORD GUESSING GAME\n");
    printf("=================================\n");

    do {
        printf("\n1. Play Game\n");
        printf("2. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            playGame();
        }
        else if (choice == 2) {
            printf("\nThanks for playing!\n");
        }
        else {
            printf("\nInvalid choice. Try again.\n");
        }

    } while (choice != 2);

    return 0;
}

// Displays the word with hidden letters
void displayWord(char word[], char guessed[]) {
    int i;

    printf("\nWord: ");

    for (i = 0; word[i] != '\0'; i++) {
        if (guessed[word[i] - 'a'] == 1) {
            printf("%c ", word[i]);
        }
        else {
            printf("_ ");
        }
    }

    printf("\n");
}

// Checks whether the guessed character exists in the word
int checkGuess(char word[], char guess) {
    int i;

    for (i = 0; word[i] != '\0'; i++) {
        if (word[i] == guess) {
            return 1;
        }
    }

    return 0;
}

// Checks whether all characters have been guessed
int isWordComplete(char word[], char guessed[]) {
    int i;

    for (i = 0; word[i] != '\0'; i++) {
        if (guessed[word[i] - 'a'] == 0) {
            return 0;
        }
    }

    return 1;
}

// Displays the letters guessed so far
void displayGuessedLetters(char guessed[]) {
    int i;

    printf("Guessed letters: ");

    for (i = 0; i < 26; i++) {
        if (guessed[i] == 1) {
            printf("%c ", 'a' + i);
        }
    }

    printf("\n");
}

// Main game function
void playGame() {

    char words[][20] = {
        "computer",
        "programming",
        "college",
        "keyboard",
        "science",
        "pointer",
        "function",
        "student"
    };

    int totalWords = 8;

    char guessed[26] = {0};

    char guess;

    int attempts = MAX_ATTEMPTS;
    int randomIndex;
    int correct;

    // Randomly selects a word
    randomIndex = rand() % totalWords;

    char word[20];

    strcpy(word, words[randomIndex]);

    printf("\nA word has been selected!\n");
    printf("You have %d incorrect attempts allowed.\n", attempts);

    while (attempts > 0) {

        displayWord(word, guessed);
        displayGuessedLetters(guessed);

        printf("Remaining attempts: %d\n", attempts);

        printf("Enter a letter: ");
        scanf(" %c", &guess);

        // Converts uppercase to lowercase
        guess = tolower((unsigned char)guess);

        // Checks whether input is an alphabet
        if (guess < 'a' || guess > 'z') {
            printf("Please enter a valid alphabet.\n");
            continue;
        }

        // Checks whether letter was already guessed
        if (guessed[guess - 'a'] == 1) {
            printf("You already guessed this letter!\n");
            continue;
        }

        // Marks the letter as guessed
        guessed[guess - 'a'] = 1;

        correct = checkGuess(word, guess);

        if (correct == 1) {
            printf("Correct guess!\n");
        }
        else {
            attempts--;
            printf("Wrong guess!\n");
        }

        // Checks whether the complete word is guessed
        if (isWordComplete(word, guessed)) {
            printf("\n=================================\n");
            printf("       YOU WON THE GAME!\n");
            printf("=================================\n");
            printf("The word was: %s\n", word);
            return;
        }
    }

    // If attempts become zero
    printf("\n=================================\n");
    printf("       GAME OVER!\n");
    printf("=================================\n");

    printf("The correct word was: %s\n", word);
}