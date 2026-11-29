/*
 * Project  : HANGMAN - Word Guessing Game
 * Course   : FOCP-I (Fundamentals of Programming in C)
 * Language : C (console based)
 *
 * Compile  : gcc -Wall -Wextra -std=c11 main.c -o hangman
 * Run      : ./hangman        (Windows: hangman.exe)
 */

#include <stdio.h>   /* printf, fgets */
#include <stdlib.h>  /* rand, srand */
#include <string.h>  /* strlen, strcpy, strchr */
#include <ctype.h>   /* isalpha, toupper */
#include <time.h>    /* time (used to seed rand) */

#define MAX_WRONG    6    /* number of wrong guesses allowed */
#define WORD_COUNT   20   /* number of words in the word list */
#define MAX_WORD_LEN 20   /* longest word we can store (with '\0') */
#define INPUT_SIZE   100  /* size of the buffer used to read input */

/* Predefined list of words: technology first, then general knowledge */
const char *wordList[WORD_COUNT] = {
    "COMPUTER", "KEYBOARD", "MONITOR", "PROGRAMMING", "ALGORITHM",
    "INTERNET", "SOFTWARE", "HARDWARE", "DATABASE", "NETWORK",
    "PROCESSOR", "COMPILER", "VARIABLE", "FUNCTION", "POINTER",
    "GALAXY", "PLANET", "MOUNTAIN", "DIAMOND", "ELEPHANT"
};

/* ---------- Function prototypes ---------- */
void showMenu(void);
void showInstructions(void);
int  readLine(char *buffer, int size);
int  getMenuChoice(void);
void pickRandomWord(char *secretWord);
void drawHangman(int wrongGuesses);
void printWord(const char *displayedWord);
int  revealLetter(const char *secretWord, char *displayedWord, char letter);
int  getGuess(char *letter, const char *guessedLetters);
void playGame(void);
int  askPlayAgain(void);

/* ---------- main: shows the menu again and again until Exit ---------- */
int main(void)
{
    int running = 1;   /* 1 = keep running, 0 = quit */
    int choice;

    /* Seed the random number generator ONCE, using the current time */
    srand((unsigned int)time(NULL));

    while (running == 1) {
        showMenu();
        choice = getMenuChoice();

        switch (choice) {
            case 1:
                /* Play at least one round, then ask if the player wants more */
                do {
                    playGame();
                } while (askPlayAgain() == 1);
                break;
            case 2:
                showInstructions();
                break;
            case 3:
                printf("\nThanks for playing Hangman. Goodbye!\n");
                running = 0;
                break;
            default:
                printf("\nInvalid choice! Please enter 1, 2 or 3.\n");
        }
    }
    return 0;
}

/* Prints the main menu */
void showMenu(void)
{
    printf("\n=============================\n");
    printf("        HANGMAN GAME\n");
    printf("=============================\n");
    printf("  1. Start New Game\n");
    printf("  2. How to Play\n");
    printf("  3. Exit\n");
    printf("-----------------------------\n");
    printf("Enter your choice (1-3): ");
}

/* Prints the rules of the game */
void showInstructions(void)
{
    printf("\n------------- HOW TO PLAY -------------\n");
    printf("1. The computer picks a secret word.\n");
    printf("2. Each letter of the word is shown as an underscore (_).\n");
    printf("3. Guess ONE letter (A-Z) at a time.\n");
    printf("4. If the letter is in the word, it is revealed.\n");
    printf("5. If not, you lose a chance and the hangman is drawn.\n");
    printf("6. You can make only %d wrong guesses.\n", MAX_WRONG);
    printf("7. Win by guessing every letter before the drawing is complete.\n");
    printf("8. Capital and small letters are treated the same.\n");
    printf("9. You cannot repeat a letter you already guessed.\n");
    printf("---------------------------------------\n");
}

/*
 * Reads one line of text from the keyboard into 'buffer'.
 * Removes the newline at the end.
 * Returns 1 on success, 0 if input has ended (EOF).
 */
int readLine(char *buffer, int size)
{
    int ch;

    if (fgets(buffer, size, stdin) == NULL) {
        return 0;                       /* no more input */
    }

    if (strchr(buffer, '\n') != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';   /* remove the newline */
    } else {
        /* The line was longer than the buffer: throw away the extra part */
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* do nothing, just skip characters */
        }
    }
    return 1;
}

/*
 * Reads the menu choice.
 * Returns 1, 2 or 3 for a valid choice, 0 for anything else.
 * If input ends (EOF), it returns 3 so the program exits cleanly.
 */
int getMenuChoice(void)
{
    char input[INPUT_SIZE];

    if (readLine(input, INPUT_SIZE) == 0) {
        return 3;
    }

    /* A valid choice is exactly one character: '1', '2' or '3' */
    if (strlen(input) == 1 && input[0] >= '1' && input[0] <= '3') {
        return input[0] - '0';          /* convert character to number */
    }
    return 0;
}

/* Picks a random word from wordList and copies it into secretWord */
void pickRandomWord(char *secretWord)
{
    int index = rand() % WORD_COUNT;    /* number from 0 to WORD_COUNT-1 */
    strcpy(secretWord, wordList[index]);
}

/* Draws the hangman. More body parts appear as wrongGuesses increases */
void drawHangman(int wrongGuesses)
{
    char head     = ' ';
    char body     = ' ';
    char leftArm  = ' ';
    char rightArm = ' ';
    char leftLeg  = ' ';
    char rightLeg = ' ';

    /* Each wrong guess adds one more part. Cases fall through on purpose. */
    switch (wrongGuesses) {
        case 6: rightLeg = '\\';   /* fall through */
        case 5: leftLeg  = '/';    /* fall through */
        case 4: rightArm = '\\';   /* fall through */
        case 3: leftArm  = '/';    /* fall through */
        case 2: body     = '|';    /* fall through */
        case 1: head     = 'O';
                break;
        default:
                break;             /* 0 wrong guesses: empty gallows */
    }

    printf("\n   +---+\n");
    printf("   |   |\n");
    printf("   %c   |\n", head);
    printf("  %c%c%c  |\n", leftArm, body, rightArm);
    printf("  %c %c  |\n", leftLeg, rightLeg);
    printf("       |\n");
    printf("=========\n");
}

/* Prints the word with spaces between characters, e.g.  C _ M _ _ T _ R */
void printWord(const char *displayedWord)
{
    int i;

    printf("\nWord: ");
    for (i = 0; displayedWord[i] != '\0'; i++) {
        printf("%c ", displayedWord[i]);
    }
    printf("\n");
}

/*
 * Checks every position of secretWord. Wherever it matches 'letter',
 * that letter is copied into displayedWord.
 * Returns how many positions were revealed (0 means a wrong guess).
 */
int revealLetter(const char *secretWord, char *displayedWord, char letter)
{
    int i;
    int count = 0;

    for (i = 0; secretWord[i] != '\0'; i++) {
        if (secretWord[i] == letter) {
            displayedWord[i] = letter;
            count++;
        }
    }
    return count;
}

/*
 * Asks the player for a letter and keeps asking until it is valid.
 * Valid = exactly one alphabet that was not guessed before.
 * The letter is stored (in capital form) at the address 'letter'.
 * Returns 1 on success, 0 if input has ended (EOF).
 */
int getGuess(char *letter, const char *guessedLetters)
{
    char input[INPUT_SIZE];
    int valid = 0;

    while (valid == 0) {
        printf("Enter a letter: ");
        if (readLine(input, INPUT_SIZE) == 0) {
            return 0;
        }

        if (strlen(input) != 1) {
            printf("Please enter exactly ONE letter.\n");
        } else if (isalpha((unsigned char)input[0]) == 0) {
            printf("Invalid input! Only letters (A-Z) are allowed.\n");
        } else {
            *letter = (char)toupper((unsigned char)input[0]);  /* a -> A */
            if (strchr(guessedLetters, *letter) != NULL) {
                printf("You already guessed '%c'. Try a different letter.\n",
                       *letter);
            } else {
                valid = 1;
            }
        }
    }
    return 1;
}

/* Plays ONE complete round of Hangman */
void playGame(void)
{
    char secretWord[MAX_WORD_LEN];
    char displayedWord[MAX_WORD_LEN];
    char guessedLetters[27] = "";   /* up to 26 letters + '\0' */
    char letter;
    int wrongGuesses = 0;
    int lettersLeft;                /* letters still hidden */
    int found;
    int length;
    int i;

    pickRandomWord(secretWord);
    length = (int)strlen(secretWord);
    lettersLeft = length;

    /* Fill displayedWord with underscores */
    for (i = 0; i < length; i++) {
        displayedWord[i] = '_';
    }
    displayedWord[length] = '\0';

    printf("\n===== NEW GAME =====\n");
    printf("The word has %d letters. You have %d wrong chances.\n",
           length, MAX_WRONG);

    /* Game loop: continues until the word is found or chances run out */
    while (wrongGuesses < MAX_WRONG && lettersLeft > 0) {
        drawHangman(wrongGuesses);
        printWord(displayedWord);
        printf("Guessed letters : %s\n", guessedLetters);
        printf("Chances left    : %d\n\n", MAX_WRONG - wrongGuesses);

        if (getGuess(&letter, guessedLetters) == 0) {
            printf("\nInput ended. Returning to menu.\n");
            return;
        }

        /* Remember this letter so it cannot be guessed again */
        guessedLetters[strlen(guessedLetters)] = letter;
        guessedLetters[strlen(guessedLetters)] = '\0';

        found = revealLetter(secretWord, displayedWord, letter);
        if (found > 0) {
            lettersLeft = lettersLeft - found;
            printf("\nGood guess! '%c' is in the word.\n", letter);
        } else {
            wrongGuesses++;
            printf("\nSorry, '%c' is not in the word.\n", letter);
        }
    }

    /* Show the final state and the result */
    drawHangman(wrongGuesses);
    printWord(displayedWord);

    if (lettersLeft == 0) {
        printf("\n*** CONGRATULATIONS! You guessed the word: %s ***\n",
               secretWord);
    } else {
        printf("\n*** GAME OVER ***\n");
        printf("The correct word was: %s\n", secretWord);
    }
}

/*
 * Asks "Play again? (y/n)" until a valid answer is given.
 * Returns 1 for yes, 0 for no (or if input ends).
 */
int askPlayAgain(void)
{
    char input[INPUT_SIZE];

    while (1) {
        printf("\nDo you want to play again? (y/n): ");
        if (readLine(input, INPUT_SIZE) == 0) {
            return 0;
        }
        if (strlen(input) == 1) {
            if (input[0] == 'y' || input[0] == 'Y') {
                return 1;
            }
            if (input[0] == 'n' || input[0] == 'N') {
                return 0;
            }
        }
        printf("Please enter y or n.\n");
    }
}
