/*
 * GameHub - OOP Project (CSC-213)
 * Instructor: Huda Sarfraz
 * 
 * Description:
 *   A polymorphic GameHub application that randomly picks from multiple
 *   text-based games derived from a common base class (Game).
 *   Demonstrates: inheritance, polymorphism, virtual functions,
 *                 encapsulation, and dynamic dispatch.
 *
 * Games included:
 *   1. Math Challenge  (Group Member 1)
 *   2. Hangman         (Group Member 2)
 *   3. Missing Number  (Group Member 3)
 *
 * AI Disclosure:
 *   Code structure and OOP design were assisted using Claude by Anthropic.
 *   All code has been reviewed and is understood by the group members.
 *   Tool used: Claude Sonnet (claude.ai) for initial scaffolding and
 *   debugging suggestions.
 */

#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <string>
#include <limits>

#include "Game.h"
#include "MathChallenge.h"
#include "Hangman.h"
#include "MissingNumber.h"

using namespace std;

void printBanner() {
    cout << "==========================================" << endl;
    cout << "         WELCOME TO GAMEHUB!              " << endl;
    cout << "    Object-Oriented Gaming Platform       " << endl;
    cout << "==========================================" << endl;
}

void printMenu() {
    cout << "\n------------------------------------------" << endl;
    cout << "  What would you like to do?" << endl;
    cout << "  1. Play a Random Game" << endl;
    cout << "  2. Pick a Specific Game" << endl;
    cout << "  3. Quit" << endl;
    cout << "------------------------------------------" << endl;
    cout << "Your choice: ";
}

void listGames(const vector<Game*>& games) {
    cout << "\nAvailable Games:" << endl;
    for (int i = 0; i < (int)games.size(); i++) {
        cout << "  " << (i + 1) << ". " << games[i]->getName() << endl;
    }
    cout << "  Enter game number: ";
}

int main() {
    srand(time(0));

    printBanner();

    // All games stored as base class pointers - POLYMORPHISM
    vector<Game*> games;
    games.push_back(new MathChallenge());
    games.push_back(new Hangman());
    games.push_back(new MissingNumber());

    int totalScore = 0;
    int gamesPlayed = 0;

    bool running = true;
    while (running) {
        printMenu();

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter 1, 2, or 3." << endl;
            continue;
        }

        switch (choice) {
            case 1: {
                // Randomly pick a game using polymorphism
                int randomIndex = rand() % games.size();
                Game* selectedGame = games[randomIndex]; // Base class pointer

                cout << "\nRandomly selected: " << selectedGame->getName() << "!" << endl;

                selectedGame->showInstructions(); // Virtual dispatch
                selectedGame->play();             // Virtual dispatch

                totalScore += selectedGame->getScore();
                gamesPlayed++;

                cout << "\n[Session Stats] Games played: " << gamesPlayed
                     << " | Total score: " << totalScore << endl;
                break;
            }
            case 2: {
                listGames(games);
                int gameChoice;
                if (!(cin >> gameChoice) || gameChoice < 1 || gameChoice > (int)games.size()) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid choice." << endl;
                    break;
                }

                Game* selectedGame = games[gameChoice - 1];
                cout << "\nYou selected: " << selectedGame->getName() << endl;

                selectedGame->showInstructions();
                selectedGame->play();

                totalScore += selectedGame->getScore();
                gamesPlayed++;

                cout << "\n[Session Stats] Games played: " << gamesPlayed
                     << " | Total score: " << totalScore << endl;
                break;
            }
            case 3:
                running = false;
                break;
            default:
                cout << "Invalid option. Please enter 1, 2, or 3." << endl;
        }
    }

    // Cleanup - delete dynamically allocated game objects
    for (Game* g : games) {
        delete g;
    }
    games.clear();

    cout << "\n===========================================" << endl;
    cout << "  Thanks for playing GameHub!" << endl;
    cout << "  Total games played : " << gamesPlayed << endl;
    cout << "  Total score        : " << totalScore  << endl;
    cout << "===========================================" << endl;

    return 0;
}
