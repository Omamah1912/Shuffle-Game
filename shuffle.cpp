#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <random>
using namespace std;

struct Card {
    string text;
    bool matched;
    int quoteID;

    Card() {
        text = "";
        matched = false;
        quoteID = -1;
    }

    Card(string t, bool m, int id) {
        text = t;
        matched = m;
        quoteID = id;
    }
};

struct Node {
    Card c;
    Node* prev;
    Node* next;

    Node(Card c1) {
        c = c1;
        prev = next = nullptr;
    }
};

int length(Node* head) {
    int c = 0;
    while (head != nullptr) {
        c++;
        head = head->next;
    }
    return c;
}

void traverse(Node* head) {
    while (head != nullptr) {
        cout << "[" << head->c.quoteID << "] " << head->c.text << endl;
        head = head->next;
    }
}

Node* insertDouble(Node* head, int pos, Card c1) {
    Node* temp = new Node(c1);

    if (pos == 1) {
        temp->next = head;
        if (head != nullptr) {
            head->prev = temp;
        }
        head = temp;
        return head;
    }

    Node* curr = head;
    for (int i = 1; i < pos - 1 && curr != nullptr; i++) {
        curr = curr->next;
    }

    if (curr == nullptr) return head;

    temp->next = curr->next;
    temp->prev = curr;

    if (curr->next != nullptr) {
        curr->next->prev = temp;
    }
    curr->next = temp;

    return head;
}

Node* Delete(Node* head, int pos) {
    if (head == nullptr) {
        return head;
    }

    if (pos == 1) {
        Node* temp = head;
        head = head->next;
        if (head != nullptr) {
            head->prev = nullptr;
        }
        delete temp;
        return head;
    }

    Node* curr = head;
    int count = 1;
    while (curr != nullptr && count < pos) {
        curr = curr->next;
        count++;
    }

    if (curr == nullptr) {
        return head;
    }

    if (curr->prev != nullptr) {
        curr->prev->next = curr->next;
    }

    if (curr->next != nullptr) {
        curr->next->prev = curr->prev;
    }

    delete curr;
    return head;
}
#include <random>

int genRandom(int num) {
    static std::random_device rd;         // seed source
    static std::mt19937 gen(rd());        // Mersenne Twister engine
    std::uniform_int_distribution<> dist(0, num);
    return dist(gen);
}

Node* shuffleCards(Node* head) {
    if (!head || !head->next) return head; // nothing to shuffle

    const int size = length(head);
    Node** arr = new Node * [size];

    Node* curr = head;
    for (int i = 0; i < size; i++) {
        arr[i] = curr;
        curr = curr->next;
    }

    // Fisher–Yates shuffle
    for (int i = size - 1; i > 0; i--) {
        int j = genRandom(i); 
        if (i != j) {
            Node* temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    for (int i = 0; i < size - 1; i++) {
        if (arr[i]->c.quoteID == arr[i + 1]->c.quoteID) {
            // find a non-conflicting position to swap with
            for (int k = i + 2; k < size; k++) {
                if ((arr[k]->c.quoteID != arr[i]->c.quoteID) &&
                    (k == size - 1 || arr[k]->c.quoteID != arr[k + 1]->c.quoteID) &&
                    (arr[i + 1]->c.quoteID != arr[k - 1]->c.quoteID)) {
                    // swap to break adjacency
                    Node* temp = arr[i + 1];
                    arr[i + 1] = arr[k];
                    arr[k] = temp;
                    break;
                }
            }
        }
    }

    // Rebuild linked list from shuffled array
    for (int i = 0; i < size; i++) {
        arr[i]->prev = (i > 0) ? arr[i - 1] : nullptr;
        arr[i]->next = (i < size - 1) ? arr[i + 1] : nullptr;
    }


    head = arr[0];
    delete[] arr; 

    return head;
}







int main() {
    Node* head = nullptr;


    head = insertDouble(head, length(head) + 1, Card("I solemnly swear", false, 1));
    head = insertDouble(head, length(head) + 1, Card("that I am up to no good", false, 1));

    head = insertDouble(head, length(head) + 1, Card("It does not do", false, 2));
    head = insertDouble(head, length(head) + 1, Card("to dwell on dreams", false, 2));

    head = insertDouble(head, length(head) + 1, Card("After all this time?", false, 3));
    head = insertDouble(head, length(head) + 1, Card("Always", false, 3));


    head = insertDouble(head, length(head) + 1, Card("One ring to rule them all", false, 4));
    head = insertDouble(head, length(head) + 1, Card("one ring to find them", false, 4));

    head = insertDouble(head, length(head) + 1, Card("Even the smallest person", false, 5));
    head = insertDouble(head, length(head) + 1, Card("can change the course of the future", false, 5));

    head = insertDouble(head, length(head) + 1, Card("Not all those", false, 6));
    head = insertDouble(head, length(head) + 1, Card("who wander are lost", false, 6));


    head = insertDouble(head, length(head) + 1, Card("Winter is coming", false, 7));
    head = insertDouble(head, length(head) + 1, Card("brace yourself", false, 7));

    head = insertDouble(head, length(head) + 1, Card("When you play the game of thrones", false, 8));
    head = insertDouble(head, length(head) + 1, Card("you win or you die", false, 8));

    head = insertDouble(head, length(head) + 1, Card("A mind needs books", false, 9));
    head = insertDouble(head, length(head) + 1, Card("as a sword needs a whetstone", false, 9));

    head = insertDouble(head, length(head) + 1, Card("To be", false, 10));
    head = insertDouble(head, length(head) + 1, Card("or not to be", false, 10));

    head = insertDouble(head, length(head) + 1, Card("It is a truth universally acknowledged", false, 11));
    head = insertDouble(head, length(head) + 1, Card("that a single man in possession of a good fortune", false, 11));

    head = insertDouble(head, length(head) + 1, Card("Call me", false, 12));
    head = insertDouble(head, length(head) + 1, Card("Ishmael", false, 12));

    head = insertDouble(head, length(head) + 1, Card("I told my wife", false, 13));
    head = insertDouble(head, length(head) + 1, Card("she was drawing her eyebrows too high", false, 13));

    head = insertDouble(head, length(head) + 1, Card("Why don't skeletons", false, 14));
    head = insertDouble(head, length(head) + 1, Card("fight each other? They have no guts", false, 14));

    head = insertDouble(head, length(head) + 1, Card("Parallel lines", false, 15));
    head = insertDouble(head, length(head) + 1, Card("have so much in common. It is a shame they will never meet", false, 15));


    head = shuffleCards(head);

    int size = length(head);
    Node** boardArr = new Node * [size];
    Node* curr = head;
    for (int i = 0; i < size; i++) {
        boardArr[i] = curr;
        curr = curr->next;
    }

    int matchedPairs = 0;
    int moves = 0;

    while (matchedPairs < size / 2) {
        //show the board
        for (int i = 0; i < size; i++) {
            if (boardArr[i]->c.matched) {
                cout << "[" << boardArr[i]->c.text << "] ";
            }
            else {
                cout << "[" << i + 1 << "] "; 
            }
        }
        cout << endl;

        int pick1, pick2;
        cout << "Pick first card: ";
        cin >> pick1;
        cout << "Pick second card: ";
        cin >> pick2;

        pick1--; pick2--;

        cout << "Card " << pick1 + 1 << ": " << boardArr[pick1]->c.text << endl;
        cout << "Card " << pick2 + 1 << ": " << boardArr[pick2]->c.text << endl;


        if (boardArr[pick1]->c.quoteID == boardArr[pick2]->c.quoteID) {
            cout << "It's a match!" << endl;
            boardArr[pick1]->c.matched = true;
            boardArr[pick2]->c.matched = true;
            matchedPairs++;
        }
        else {
            cout << "No match. Try again." << endl;
        }

        moves++;
    }

    // Game end
    cout << "You matched all cards in " << moves << " moves!" << endl;

    delete[] boardArr;
    return 0;
}
