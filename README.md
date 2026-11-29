# Project_Hangman

**HANGMAN – Word Guessing Game** | FOCP-I (Fundamentals of Programming in C) Mini Project

A console-based Hangman game written in C. The computer picks a secret word and the player guesses it one letter at a time. Six wrong guesses and the hangman is complete!

## Team Members :
 Sahil Makkar,
Shaurya Jain,
Aayush Sharma,
Karnik Tanwar,
Golu kumar Ojha




## Description

The program shows a menu with three options: Start New Game, How to Play and Exit. In a game, the computer randomly chooses a word from a list of 20 words (computers, technology and general knowledge) and shows each letter as an underscore. The player guesses one alphabet at a time. A correct letter is revealed in every position where it occurs. A wrong letter costs one of the six chances and adds a part to the ASCII hangman drawing. The player wins by revealing the whole word, or loses (GAME OVER) when the drawing is complete, after which the correct word is shown. After each round the player can choose to play again without restarting the program.

## Features

- Menu-driven program (Start New Game / How to Play / Exit)
- Random word selection from 20 predefined words using `rand()` and `srand()`
- Hidden word shown with underscores, e.g. `_ _ _ _ _ _ _ _`
- Six wrong attempts with a hangman drawing that updates after every wrong guess
- Input validation: rejects numbers, special characters, empty input and more than one character
- Rejects a letter that was already guessed
- Uppercase and lowercase guesses are treated the same
- Shows guessed letters and chances left on every turn
- Congratulations message on a win; GAME OVER and the correct word on a loss
- Replay option after every round

## Sample Output

```
=============================
        HANGMAN GAME
=============================
  1. Start New Game
  2. How to Play
  3. Exit
-----------------------------
Enter your choice (1-3): 1

===== NEW GAME =====
The word has 8 letters. You have 6 wrong chances.

   +---+
   |   |
   O   |
       |
       |
       |
=========

Word: _ _ _ _ _ _ _ _
Guessed letters : N
Chances left    : 5
```

## How to Compile and Run

You need the GCC compiler installed.

```bash
gcc -Wall -Wextra -std=c11 main.c -o hangman
./hangman
```

On Windows (MinGW / Code::Blocks terminal), run `hangman.exe` instead of `./hangman`.

## Project Structure

```
Project_Hangman/
├── main.c            # complete source code
├── README.md         # this file
├── screenshots/      # output screenshots (menu, gameplay, result)
└── docs/             # completed project documentation (DOCX/PDF)
```

## C Concepts Used

Variables and data types, character arrays and strings, functions, pointers, loops, if-else, switch, random number generation (`rand`, `srand`, `time`) and input validation.

## Author(s)

Sahil Makkar,
Shaurya Jain,
Aayush Sharma,
Karnik Tanwar,
Golu kumar Ojha
