README - GameHub (CSC-213 OOP Project)
=======================================

Course  : Object Oriented Programming (CSC-213)
Project : GameHub / PuzzleChallenge App
Date    : May 2026

---

PURPOSE OF FILES
----------------

Game.h
  Base class provided by the instructor.
  Defines the abstract interface (play, showInstructions) that all
  derived game classes must implement. Uses pure virtual functions
  to enforce the contract, enabling polymorphism via base-class pointers.

MathChallenge.h
  Derived game class (Group Member 1).
  Generates 5 random arithmetic questions (addition, subtraction,
  multiplication). Player types answers; each correct answer = 1 point.

Hangman.h
  Derived game class (Group Member 2).
  Classic word-guessing game. A hidden word is chosen from a programming-
  themed word list. Player guesses one letter at a time. Up to 6 wrong
  guesses allowed before the game ends. Score = (max_wrong - wrong_count + 1).

MissingNumber.h
  Derived game class (Group Member 3).
  Shows a number sequence (arithmetic / geometric / squares) with one
  number hidden. Player identifies the missing number. 5 rounds, 1 point
  per correct answer.

main.cpp
  Application entry point. Stores all game objects as Game* (base class
  pointers), demonstrating runtime polymorphism. On "Random Game" choice,
  picks a game randomly and calls play() via the base pointer.

---

HOW TO COMPILE
--------------

  g++ -o GameHub main.cpp -std=c++17

HOW TO RUN
----------

  ./GameHub        (Linux / Mac)
  GameHub.exe      (Windows)

---

OOP CONCEPTS DEMONSTRATED
--------------------------

  - Inheritance       : MathChallenge, Hangman, MissingNumber all derive from Game
  - Polymorphism      : Games are called via Game* pointer; correct derived play()
                        is invoked at runtime through virtual dispatch
  - Encapsulation     : Each game manages its own state (score, secret word, etc.)
  - Abstraction       : Game base class defines what a game must do, not how

---

AI DISCLOSURE
-------------

  Tool: Claude by Anthropic (claude.ai)
  Used for:
    - Initial class scaffolding and OOP structure suggestion
    - Reviewing for memory management (delete in main)
    - Debugging pointer/virtual function usage

  All code was read, understood, and could be defended by group members.

---

GITHUB
------

  Each group member posts their individual Game file (.h) to this repository.
  Other groups may clone/fork and add these games to their own GameHub.

  To integrate another group's game:
    1. Copy their .h file into this folder
    2. #include it in main.cpp
    3. Add  games.push_back(new TheirGame());  in main()
    4. Recompile — no other changes needed (thanks to polymorphism!)
