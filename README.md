# 🎮 Hangman Game in C++

A two player Hangman game that runs in the Windows console. Player 1 enters a secret word, and Player 2 tries to guess it one character at a time.

## ✨ Features

* The secret word stays hidden while Player 1 types it.
* Guesses are not case sensitive.
* The hangman is drawn step by step, next to a picture of the complete figure.
* Wrong characters are listed on screen.
* Repeating a wrong character does not cost another chance.
* A summary shows the number of games played and the wins of each player.

## 🕹️ How to Play

1. Player 1 types a word of up to 20 characters and presses **Enter**.
2. Player 2 guesses one character at a time.
3. Player 2 wins by revealing the whole word.
4. Player 1 wins if Player 2 makes 6 wrong guesses.
5. Press **N** to stop and see the summary, or any other key to play again.

## 🚀 How to Run

**Requirements:** Windows and a C++ compiler such as MinGW (g++). The game uses `conio.h`, so it does not run on Linux or macOS without changes.

```bash
g++ Hangman.cpp -o hangman.exe
chcp 65001
.\hangman.exe
```

The `chcp 65001` command helps the console display emojis. Some older consoles may still not show them correctly.

## 🧠 Concepts Used

* Structures
* Character arrays
* Functions and pass by reference
* Loops and conditional statements

## ⚠️ Known Limitations

* Backspace does not work while entering the secret word.
* An empty secret word is accepted.
* Roles do not switch between rounds. Player 1 always sets the word.
