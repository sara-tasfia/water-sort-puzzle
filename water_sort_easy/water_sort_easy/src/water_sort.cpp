// Water Sort Puzzle - Easy Version (CSE 207)
// No vector is used. Only plain arrays and a struct are used.
//
// Setup (as in the assignment):
//   6 tubes, each tube holds up to 4 liquids, 4 colors (R, G, B, Y)
//   At the start, 4 tubes are filled with the 4 colors randomly; 2 tubes are empty.
//
// Rules:
//   1. A pour is allowed only if the top color of the source matches the top color
//      of the destination (or the destination is empty), and the destination has
//      enough space for the whole top block.
//   2. One pour moves the whole top block of the same color at once.
//   3. A tube is sorted when it holds only one color.
//   4. The game is solved when every tube holds only one color (or is empty).

#include <iostream>
#include <cstdlib>
#include <cstring>
#include <ctime>
using namespace std;

const int TUBES = 6;
const int CAP = 4;
const int COLORS = 4;
const char NAMES[COLORS] = {'R', 'G', 'B', 'Y'};

const int KEYLEN = TUBES * (CAP + 1);   // length of a state string
const int TABLE_SIZE = 262144;          // visited table size (power of 2)
const int MAX_PATH = 500;               // maximum number of moves in a solution

// ---------- Stack (tube) ----------
// data[0] = bottom, data[top-1] = top
struct Tube {
    int data[CAP];
    int top;
};

// ---------- Visited table (simple hash set) ----------
char table[TABLE_SIZE][KEYLEN + 1];    // empty slot has '\0' in position 0
int tableCount = 0;

// ---------- Solution path ----------
int pathFrom[MAX_PATH];
int pathTo[MAX_PATH];
int pathAmt[MAX_PATH];
int pathCol[MAX_PATH];
int pathLen = 0;

// Color at the top of a tube
int topColor(Tube &t) {
    return t.data[t.top - 1];
}

// Number of same-colored liquids at the top
int topBlock(Tube &t) {
    if (t.top == 0) return 0;
    int c = topColor(t);
    int k = 0;
    for (int i = t.top - 1; i >= 0 && t.data[i] == c; i--) k++;
    return k;
}

// Is the tube filled with only one color?
bool isUniform(Tube &t) {
    return t.top == 0 || topBlock(t) == t.top;
}

// Can we pour from 'from' into 'to'?
bool canPour(Tube s[], int from, int to) {
    if (from == to) return false;
    if (s[from].top == 0) return false;
    if (s[to].top > 0 && topColor(s[to]) != topColor(s[from])) return false;
    if (CAP - s[to].top < topBlock(s[from])) return false;  // not enough space
    return true;
}

// Pour the top block; returns how many liquids were moved
int doPour(Tube s[], int from, int to) {
    int amt = topBlock(s[from]);   // canPour already checked the space
    for (int i = 0; i < amt; i++) {
        s[to].data[s[to].top] = s[from].data[s[from].top - 1];
        s[to].top++;
        s[from].top--;
    }
    return amt;
}

// Undo a pour (used by backtracking)
void undoPour(Tube s[], int from, int to, int amt) {
    for (int i = 0; i < amt; i++) {
        s[from].data[s[from].top] = s[to].data[s[to].top - 1];
        s[from].top++;
        s[to].top--;
    }
}

// Is the whole puzzle solved?
bool isSolved(Tube s[]) {
    int used[COLORS];
    for (int c = 0; c < COLORS; c++) used[c] = 0;

    for (int t = 0; t < TUBES; t++) {
        if (s[t].top == 0) continue;
        if (!isUniform(s[t])) return false;
        int c = topColor(s[t]);
        if (used[c]) return false;   // same color in two tubes
        used[c] = 1;
    }
    return true;
}

// Convert the state into a string (used as a key for the visited table)
void encode(Tube s[], char key[]) {
    int p = 0;
    for (int t = 0; t < TUBES; t++) {
        for (int k = 0; k < CAP; k++) {
            if (k < s[t].top) key[p] = '0' + s[t].data[k];
            else key[p] = '-';
            p++;
        }
        key[p] = '|';
        p++;
    }
    key[p] = '\0';
}

// Simple hash function: string -> index
unsigned int hashKey(char key[]) {
    unsigned int h = 5381;
    for (int i = 0; key[i] != '\0'; i++) {
        h = h * 33 + (unsigned char)key[i];
    }
    return h & (TABLE_SIZE - 1);
}

// Returns true if the state was already visited.
// If not, it is added to the table.
bool seenOrAdd(char key[]) {
    if (tableCount > TABLE_SIZE * 7 / 10) return false; // table is nearly full
    unsigned int idx = hashKey(key);
    while (table[idx][0] != '\0') {
        if (strcmp(table[idx], key) == 0) return true;  // already visited
        idx = (idx + 1) & (TABLE_SIZE - 1);
    }
    strcpy(table[idx], key);
    tableCount++;
    return false;
}

// ---------- DFS + Backtracking ----------
bool solve(Tube s[]) {
    if (isSolved(s)) return true;

    char key[KEYLEN + 1];
    encode(s, key);
    if (seenOrAdd(key)) return false;

    for (int i = 0; i < TUBES; i++) {
        for (int j = 0; j < TUBES; j++) {
            if (!canPour(s, i, j)) continue;
            if (pathLen >= MAX_PATH) return false;

            int col = topColor(s[i]);
            int amt = doPour(s, i, j);

            pathFrom[pathLen] = i;
            pathTo[pathLen] = j;
            pathAmt[pathLen] = amt;
            pathCol[pathLen] = col;
            pathLen++;

            if (solve(s)) return true;

            pathLen--;                 // backtrack
            undoPour(s, i, j, amt);
        }
    }
    return false;
}

// ---------- Random start ----------
// 4 tubes get 4 random liquids each; the other 2 tubes stay empty
void randomStart(Tube s[]) {
    int liquids[COLORS * CAP];
    int n = 0;
    for (int c = 0; c < COLORS; c++)
        for (int k = 0; k < CAP; k++)
            liquids[n++] = c;

    // shuffle
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = liquids[i];
        liquids[i] = liquids[j];
        liquids[j] = tmp;
    }

    for (int t = 0; t < TUBES; t++) s[t].top = 0;
    for (int t = 0; t < COLORS; t++) {
        for (int k = 0; k < CAP; k++)
            s[t].data[k] = liquids[t * CAP + k];
        s[t].top = CAP;
    }
}

// ---------- Print ----------
void printState(Tube s[]) {
    for (int lvl = CAP - 1; lvl >= 0; lvl--) {
        cout << "  ";
        for (int t = 0; t < TUBES; t++) {
            if (lvl < s[t].top) cout << "[" << NAMES[s[t].data[lvl]] << "] ";
            else cout << "[.] ";
        }
        cout << "\n";
    }
    cout << "  ";
    for (int t = 0; t < TUBES; t++) cout << " T" << t << " ";
    cout << "\n";
}

// ---------- Main ----------
int main() {
    srand((unsigned)time(0));

    Tube s[TUBES];
    randomStart(s);

    cout << "=== Initial State ===\n";
    printState(s);

    if (!solve(s)) {
        cout << "\nThis state cannot be solved.\n";
    } else {
        cout << "\n=== Solution (" << pathLen << " moves) ===\n";
        for (int i = 0; i < pathLen; i++) {
            cout << "Step " << i + 1 << ": T" << pathFrom[i]
                 << " -> T" << pathTo[i]
                 << "  (color " << NAMES[pathCol[i]] << " x" << pathAmt[i] << ")\n";
        }
        cout << "\n=== Final State ===\n";
        printState(s);
        cout << "Solved? " << (isSolved(s) ? "YES" : "NO") << "\n";
    }

    cout << "\nPress Enter to exit...";
    cin.get();
    return 0;
}
