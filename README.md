# Binary Search Guesser

A sleek, modern Windows desktop application built with pure C and the Win32 API. This program demonstrates the **Binary Search** algorithm in an interactive and visual way. Think of a number within a specified range, and the program will guess it efficiently!

## ✨ Features

- **Interactive Binary Search**: The program intelligently guesses your secret number by dividing the search range in half every turn.
- **Modern Dark UI**: Features a beautiful Material Dark theme with custom owner-drawn rounded buttons and an elegant typography system (using Segoe UI).
- **Dynamic Layout**: The application window smartly auto-resizes to reveal the restart options once the number has been successfully guessed.
- **Lightweight**: Written entirely in C using the native Windows API, requiring no heavy external frameworks.

## 🎮 How to Play

1. Set your custom range by entering the **MINIMUM** and **MAXIMUM** values.
2. Click **RECOMMEND** to start. The program will suggest its first guess.
3. If your secret number is lower than the guess, click **< LESS**.
4. If your secret number is higher than the guess, click **> GREATER**.
5. The program will automatically pinpoint your number in the fewest possible steps.
6. Once found, click **RESTART** to play again!

## 🛠️ Compilation

This project can be easily compiled using GCC (MinGW) on Windows. 

Open your terminal in the project directory and run the following command:

```bash
gcc guesser.c -o guesser.exe -mwindows
```

*Note: The `-mwindows` flag ensures that the application runs directly as a GUI program without spawning a background console window.*
