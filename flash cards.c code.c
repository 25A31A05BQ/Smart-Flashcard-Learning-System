#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>

using namespace std;

struct FlashCard {
    string question;
    string answer;
    int correctCount;

    FlashCard(string q, string a)
        : question(q), answer(a), correctCount(0) {}
};

class FlashCardSystem {
private:
    vector<FlashCard> cards;

public:
    void addCard() {
        string question, answer;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Question: ";
        getline(cin, question);

        cout << "Enter Answer: ";
        getline(cin, answer);

        cards.emplace_back(question, answer);

        cout << "Flash card added successfully!\n";
    }

    void viewCards() {
        if (cards.empty()) {
            cout << "No flash cards available.\n";
            return;
        }

        cout << "\n----- Flash Cards -----\n";

        for (size_t i = 0; i < cards.size(); i++) {
            cout << i + 1 << ". Question: " << cards[i].question
                 << "\n   Answer: " << cards[i].answer
                 << "\n   Correct Score: " << cards[i].correctCount
                 << "\n\n";
        }
    }

    void studyCards() {
        if (cards.empty()) {
            cout << "No flash cards available.\n";
            return;
        }

        sort(cards.begin(), cards.end(),
             [](const FlashCard& a, const FlashCard& b) {
                 return a.correctCount < b.correctCount;
             });

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\n===== Study Session =====\n";

        for (auto& card : cards) {
            string userAnswer;

            cout << "\nQuestion: " << card.question << "\n";
            cout << "Your Answer: ";
            getline(cin, userAnswer);

            if (userAnswer == card.answer) {
                cout << "Correct!\n";
                card.correctCount++;
            } else {
                cout << "Wrong!\n";
                cout << "Correct Answer: " << card.answer << "\n";
            }
        }
    }
};

int main() {
    FlashCardSystem system;
    int choice;

    do {
        cout << "\n===== SMART FLASH CARDS LEARNING SYSTEM =====\n";
        cout << "1. Add Flash Card\n";
        cout << "2. View Flash Cards\n";
        cout << "3. Study Flash Cards\n";
        cout << "4. Exit\n";
        cout << "Enter Choice: ";

        cin >> choice;

        switch (choice) {
            case 1:
                system.addCard();
                break;

            case 2:
                system.viewCards();
                break;

            case 3:
                system.studyCards();
                break;

            case 4:
                cout << "Thank you for using the system!\n";
                break;

            default:
                cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 4);

    return 0;
}
