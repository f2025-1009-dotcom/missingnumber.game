#ifndef MISSINGNUMBER_H
#define MISSINGNUMBER_H

#include "Game.h"
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

// AI Disclosure: This class was structured with assistance from Claude (Anthropic).
// Logic and OOP design were reviewed and understood by the student.

class MissingNumber : public Game {
private:
    int numRounds;

    // Generates a sequence and hides one number. Returns the missing number.
    int generateSequence(int round) {
        int seqType = rand() % 3; // 0=arithmetic, 1=geometric, 2=squares
        int missingIndex = rand() % 5 + 1; // position 1-5 (out of 6 elements)
        int missingValue = 0;

        vector<int> sequence(6);

        if (seqType == 0) {
            // Arithmetic: start + i * step
            int start = rand() % 10 + 1;
            int step  = rand() % 5 + 1;
            cout << "Round " << round << " | Arithmetic sequence: ";
            for (int i = 0; i < 6; i++) {
                sequence[i] = start + i * step;
            }
        } else if (seqType == 1) {
            // Geometric: start * r^i  (small ratio to stay readable)
            int start = rand() % 3 + 1;
            int ratio = rand() % 2 + 2; // ratio 2 or 3
            cout << "Round " << round << " | Geometric sequence: ";
            int val = start;
            for (int i = 0; i < 6; i++) {
                sequence[i] = val;
                val *= ratio;
            }
        } else {
            // Perfect squares: n^2 starting from a random n
            int base = rand() % 5 + 1;
            cout << "Round " << round << " | Squares sequence: ";
            for (int i = 0; i < 6; i++) {
                sequence[i] = (base + i) * (base + i);
            }
        }

        missingValue = sequence[missingIndex - 1];

        for (int i = 0; i < 6; i++) {
            if (i == missingIndex - 1)
                cout << "__ ";
            else
                cout << sequence[i] << " ";
        }
        cout << endl;

        return missingValue;
    }

public:
    MissingNumber() : Game("Find the Missing Number"), numRounds(5) {
        srand(time(0));
    }

    void showInstructions() override {
        cout << "\n=== FIND THE MISSING NUMBER ===" << endl;
        cout << "A number sequence will be shown with one number replaced by __." << endl;
        cout << "Identify the missing number based on the pattern." << endl;
        cout << "Sequence types: arithmetic, geometric, perfect squares." << endl;
        cout << numRounds << " rounds. Each correct answer = 1 point." << endl;
        cout << "Press Enter to start...\n";
        cin.ignore();
        cin.get();
    }

    void play() override {
        score = 0;

        cout << "\n--- Missing Number Game Started ---" << endl;

        for (int i = 1; i <= numRounds; i++) {
            int correct = generateSequence(i);
            cout << "Your answer: ";

            int answer;
            if (!(cin >> answer)) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input. Skipping." << endl;
                continue;
            }

            if (answer == correct) {
                cout << "Correct! +1 point\n" << endl;
                score++;
            } else {
                cout << "Wrong! The answer was: " << correct << "\n" << endl;
            }
        }

        cout << "Missing Number Game Over! Score: " << score << "/" << numRounds << endl;
    }
};

#endif // MISSINGNUMBER_H
