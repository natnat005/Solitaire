#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include <ctime>
using namespace std;

struct Card {
    string suit;
    int value;
    string name;
};

struct Move {
    int r1, c1, r2, c2;
};

class SimpleSolitaire {
private:
    int numDecks;
    int targetSum;
    int numRows;
    int numCols;
    vector<vector<Card>> tableau;
    vector<Card> stock;
    int wins;
    int losses;

    Card emptyCard() {
        Card c;
        c.suit = "";
        c.value = 0;
        c.name = "   ";
        return c;
    }

    string valueName(int v) {
        if (v == 1) return "A";
        if (v == 11) return "J";
        if (v == 12) return "Q";
        if (v == 13) return "K";
        return to_string(v);
    }

    vector<Card> buildDeck() {
        vector<string> suits;
        suits.push_back("Spades");
        suits.push_back("Hearts");
        suits.push_back("Diamonds");
        suits.push_back("Clubs");

        vector<Card> deck;
        for (int s = 0; s < (int)suits.size(); s++) {
            for (int v = 1; v <= 13; v++) {
                Card c;
                c.suit = suits[s];
                c.value = v;
                c.name = valueName(v) + "-" + suits[s];
                deck.push_back(c);
            }
        }
        return deck;
    }

    void shuffleDeck(vector<Card>& deck) {
        mt19937 rng((unsigned int)time(0));
        shuffle(deck.begin(), deck.end(), rng);
    }

    bool isAdjacent(int r1, int c1, int r2, int c2) {
        int dr = abs(r1 - r2);
        int dc = abs(c1 - c2);
        return (dr <= 1 && dc <= 1) && !(dr == 0 && dc == 0);
    }

    bool isValidPair(int r1, int c1, int r2, int c2) {
        if (r1 < 0 || r1 >= numRows || c1 < 0 || c1 >= numCols) return false;
        if (r2 < 0 || r2 >= numRows || c2 < 0 || c2 >= numCols) return false;
        if (tableau[r1][c1].value == 0 || tableau[r2][c2].value == 0) return false;
        if (!isAdjacent(r1, c1, r2, c2)) return false;
        return (tableau[r1][c1].value + tableau[r2][c2].value == targetSum);
    }

    bool isValidSingle(int r, int c) {
        if (r < 0 || r >= numRows || c < 0 || c >= numCols) return false;
        if (tableau[r][c].value == 0) return false;
        return (tableau[r][c].value == targetSum);
    }

    void fillFromStock() {
        for (int c = 0; c < numCols; c++) {
            if (!stock.empty() && tableau[0][c].value == 0) {
                tableau[0][c] = stock.back();
                stock.pop_back();
            }
        }
    }

    void dropCards() {
        for (int c = 0; c < numCols; c++) {
            for (int r = numRows - 1; r > 0; r--) {
                if (tableau[r][c].value == 0) {
                    for (int above = r - 1; above >= 0; above--) {
                        if (tableau[above][c].value != 0) {
                            tableau[r][c] = tableau[above][c];
                            tableau[above][c] = emptyCard();
                            break;
                        }
                    }
                }
            }
        }
        fillFromStock();
    }

    bool columnEmpty(int c) {
        for (int r = 0; r < numRows; r++) {
            if (tableau[r][c].value != 0) return false;
        }
        return true;
    }

    void fillEmptyColumn(int c) {
        for (int other = 0; other < numCols; other++) {
            if (other != c && !columnEmpty(other)) {
                int topRow = -1;
                for (int r = 0; r < numRows; r++) {
                    if (tableau[r][other].value != 0) {
                        topRow = r;
                        break;
                    }
                }
                if (topRow != -1) {
                    Card top = tableau[topRow][other];
                    tableau[0][c] = top;
                    tableau[topRow][other] = emptyCard();
                    cout << "Column " << c + 1 << " was empty. Moved " << top.name << " from column " << other + 1 << ".\n";
                    return;
                }
            }
        }
    }

    void printTableau() {
        cout << "\n    ";
        for (int c = 0; c < numCols; c++) cout << "Col" << c + 1 << "        ";
        cout << "\n";
        for (int r = 0; r < numRows; r++) {
            cout << "Row" << r + 1 << " ";
            for (int c = 0; c < numCols; c++) {
                if (tableau[r][c].value == 0) cout << "[       ]  ";
                else {
                    string n = tableau[r][c].name;
                    while ((int)n.size() < 7) n += " ";
                    cout << "[" << n << "]  ";
                }
            }
            cout << "\n";
        }
        cout << "Stock: " << stock.size() << " cards remaining.\n\n";
    }

    vector<Move> findAllPairs() {
        vector<Move> moves;
        for (int r1 = 0; r1 < numRows; r1++) {
            for (int c1 = 0; c1 < numCols; c1++) {
                if (tableau[r1][c1].value == 0) continue;
                if (isValidSingle(r1, c1)) {
                    Move m;
                    m.r1 = r1; m.c1 = c1; m.r2 = -1; m.c2 = -1;
                    moves.push_back(m);
                    continue;
                }
                for (int r2 = 0; r2 < numRows; r2++) {
                    for (int c2 = 0; c2 < numCols; c2++) {
                        if (r2 == r1 && c2 <= c1) continue;
                        if (isValidPair(r1, c1, r2, c2)) {
                            Move m;
                            m.r1 = r1; m.c1 = c1; m.r2 = r2; m.c2 = c2;
                            moves.push_back(m);
                        }
                    }
                }
            }
        }
        return moves;
    }

    bool tableauEmpty() {
        for (int r = 0; r < numRows; r++)
            for (int c = 0; c < numCols; c++)
                if (tableau[r][c].value != 0) return false;
        return true;
    }

    int scoreTableau() {
        int total = 0;
        for (int r = 0; r < numRows; r++)
            for (int c = 0; c < numCols; c++)
                total += tableau[r][c].value;
        return total;
    }

    void removeMove(Move mv) {
        if (mv.r2 == -1) {
            cout << "Removed: " << tableau[mv.r1][mv.c1].name << "\n";
            tableau[mv.r1][mv.c1] = emptyCard();
        }
        else {
            cout << "Removed: " << tableau[mv.r1][mv.c1].name << " and " << tableau[mv.r2][mv.c2].name << "\n";
            tableau[mv.r1][mv.c1] = emptyCard();
            tableau[mv.r2][mv.c2] = emptyCard();
        }
        dropCards();
        for (int c = 0; c < numCols; c++) {
            if (columnEmpty(c)) fillEmptyColumn(c);
        }
    }

    void computerPlay() {
        cout << "\nComputer is playing...\n";
        bool moved = true;
        while (moved && !tableauEmpty()) {
            moved = false;
            printTableau();
            vector<Move> moves = findAllPairs();
            if (moves.empty()) {
                cout << "Computer: no more moves.\n";
                break;
            }
            Move best = moves[0];
            removeMove(best);
            moved = true;
        }
    }

    void setup() {
        cout << "Number of decks (1 or 2): ";
        cin >> numDecks;
        while (numDecks != 1 && numDecks != 2) {
            cout << "Enter 1 or 2: ";
            cin >> numDecks;
        }

        cout << "Target sum (13, 14, 15, 16, or 17): ";
        cin >> targetSum;
        while (targetSum < 13 || targetSum > 17) {
            cout << "Enter 13-17: ";
            cin >> targetSum;
        }

        cout << "Number of rows (3, 4, or 5): ";
        cin >> numRows;
        while (numRows < 3 || numRows > 5) {
            cout << "Enter 3, 4, or 5: ";
            cin >> numRows;
        }

        cout << "Number of columns (3, 4, or 5): ";
        cin >> numCols;
        while (numCols < 3 || numCols > 5) {
            cout << "Enter 3, 4, or 5: ";
            cin >> numCols;
        }

        vector<Card> fullDeck;
        for (int i = 0; i < numDecks; i++) {
            vector<Card> d = buildDeck();
            fullDeck.insert(fullDeck.end(), d.begin(), d.end());
        }
        shuffleDeck(fullDeck);

        tableau.assign(numRows, vector<Card>(numCols, emptyCard()));
        int dealt = numRows * numCols;
        for (int i = 0; i < dealt && !fullDeck.empty(); i++) {
            int r = i / numCols;
            int c = i % numCols;
            tableau[r][c] = fullDeck.back();
            fullDeck.pop_back();
        }
        stock = fullDeck;
    }

public:
    SimpleSolitaire() {
        wins = 0;
        losses = 0;
        numDecks = 1;
        targetSum = 13;
        numRows = 5;
        numCols = 5;
    }

    void play() {
        cout << "\n=== Simple Solitaire ===\n";
        setup();

        int choice;
        cout << "\nOptions:\n1. Play yourself\n2. Let computer play\nChoice: ";
        cin >> choice;

        if (choice == 2) {
            computerPlay();
            int score = scoreTableau();
            cout << "\nFinal tableau score: " << score << "\n";
            if (tableauEmpty() || score < 50) { cout << "Win!\n"; wins++; }
            else { cout << "Lose.\n"; losses++; }
            return;
        }

        bool playing = true;
        while (playing) {
            printTableau();
            vector<Move> moves = findAllPairs();

            if (moves.empty() && stock.empty()) {
                cout << "No moves left.\n";
                break;
            }

            cout << "Options:\n1. Pick a pair\n2. Get hint\n3. Let computer finish\n4. Quit\nChoice: ";
            int opt;
            cin >> opt;

            if (opt == 4) {
                playing = false;
                break;
            }

            if (opt == 3) {
                computerPlay();
                break;
            }

            if (opt == 2) {
                if (moves.empty()) {
                    cout << "No valid pairs found.\n";
                }
                else {
                    cout << "Possible moves:\n";
                    for (int i = 0; i < (int)moves.size(); i++) {
                        Move mv = moves[i];
                        if (mv.r2 == -1)
                            cout << "  Remove: Row" << mv.r1 + 1 << " Col" << mv.c1 + 1 << " (" << tableau[mv.r1][mv.c1].name << ")\n";
                        else
                            cout << "  Row" << mv.r1 + 1 << " Col" << mv.c1 + 1 << " (" << tableau[mv.r1][mv.c1].name << ") + Row" << mv.r2 + 1 << " Col" << mv.c2 + 1 << " (" << tableau[mv.r2][mv.c2].name << ")\n";
                    }
                }
                continue;
            }

            if (opt == 1) {
                cout << "Single card removal? (1=yes, 0=no): ";
                int single;
                cin >> single;

                if (single) {
                    cout << "Enter row and column: ";
                    int r, c;
                    cin >> r >> c;
                    r--; c--;
                    if (!isValidSingle(r, c)) {
                        cout << "Invalid selection.\n";
                        continue;
                    }
                    Move mv;
                    mv.r1 = r; mv.c1 = c; mv.r2 = -1; mv.c2 = -1;
                    removeMove(mv);
                }
                else {
                    cout << "Enter row1 col1 row2 col2: ";
                    int r1, c1, r2, c2;
                    cin >> r1 >> c1 >> r2 >> c2;
                    r1--; c1--; r2--; c2--;
                    if (!isValidPair(r1, c1, r2, c2)) {
                        cout << "Invalid pair. Cards must be adjacent and sum to " << targetSum << ".\n";
                        continue;
                    }
                    Move mv;
                    mv.r1 = r1; mv.c1 = c1; mv.r2 = r2; mv.c2 = c2;
                    removeMove(mv);
                }
            }
        }

        if (tableauEmpty()) {
            cout << "Tableau cleared! You win!\n";
            wins++;
        }
        else {
            int score = scoreTableau();
            cout << "Final score: " << score << "\n";
            if (score < 50) { cout << "You win!\n"; wins++; }
            else { cout << "You lose.\n"; losses++; }
        }

        cout << "Record: " << wins << " wins, " << losses << " losses.\n";
    }

    void runGame() {
        char again = 'y';
        while (again == 'y' || again == 'Y') {
            play();
            cout << "\nPlay again? (y/n): ";
            cin >> again;
        }
        cout << "Final record: " << wins << " wins, " << losses << " losses.\n";
    }
};

int main() {
    SimpleSolitaire game;
    game.runGame();
    return 0;
}