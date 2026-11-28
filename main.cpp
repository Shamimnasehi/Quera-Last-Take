/*
 * Quera - "Last Take" (آخرین برداشت)
 *
 * Problem: n columns at sorted positions x_1 < ... < x_n. A panel of length T
 * covers [a, a + T]. Every panel must have at least k columns under it.
 * For every k in 1..n, find the minimum number of panels covering [x_1, x_n],
 * or -1 if impossible.
 *
 * Idea (greedy, for a fixed k):
 *   Keep `reach` = right end of the covered prefix [x_1, reach]. The next panel
 *   must start at some a <= reach (no gap), and we want a + T as large as
 *   possible. Let p be the last column <= reach + T. A valid panel has its
 *   k columns among columns <= p, so its leftmost column index is <= p - k + 1.
 *   Among start columns i <= p - k + 1 whose own panel [x_i, x_i + T] holds
 *   >= k columns, take the largest i. The best start is then min(reach, x_i):
 *     - if x_i <= reach, start at x_i (panel holds >= k columns by choice of i);
 *     - if x_i > reach, start at reach: [reach, reach + T] still contains
 *       columns i..p, which are >= k of them.
 *   No valid start can be further right, so jumping as far as possible each
 *   step is optimal (standard interval-cover exchange argument).
 *
 *   To answer all k, process k from n down to 1 and keep an ordered set of
 *   start columns whose panel holds >= k columns; it only grows as k drops.
 *
 * Complexity:
 *   An optimal cover never has a point under 3 panels, so it uses at most
 *   about 2n / k panels. Summed over k this is O(n log n) greedy steps, each
 *   O(log n) -> O(n log^2 n) time, O(n) memory.
 */

#include <algorithm>
#include <iostream>
#include <set>
#include <vector>

using namespace std;

// Positions and T are up to 1e9, so x + T can reach 2e9 and overflow int.
using Coord = long long;

struct Input {
    int columnCount;
    Coord panelLength;
    vector<Coord> positions;
};

Input readInput() {
    Input input;
    cin >> input.columnCount >> input.panelLength;
    input.positions.resize(input.columnCount);
    for (Coord& position : input.positions) cin >> position;
    return input;
}

// Index of the last column whose position is <= limit (-1 if none).
int lastColumnAtOrBefore(const vector<Coord>& positions, Coord limit) {
    return int(upper_bound(positions.begin(), positions.end(), limit) - positions.begin()) - 1;
}

// columnsUnder[i] = number of columns in [x_i, x_i + T].
vector<int> countColumnsUnderPanels(const vector<Coord>& positions, Coord panelLength) {
    int n = positions.size();
    vector<int> columnsUnder(n);
    for (int i = 0; i < n; i++)
        columnsUnder[i] = lastColumnAtOrBefore(positions, positions[i] + panelLength) - i + 1;
    return columnsUnder;
}

// Greedy cover for one k. `validStarts` holds the columns i whose panel
// [x_i, x_i + T] contains at least k columns. Returns -1 if impossible.
int minPanelsForK(const vector<Coord>& positions, Coord panelLength, int k,
                  const set<int>& validStarts) {
    Coord reach = positions.front();
    Coord target = positions.back();
    int panels = 0;

    while (true) {
        int lastReachable = lastColumnAtOrBefore(positions, reach + panelLength);
        int maxLeftColumn = lastReachable - k + 1;
        if (maxLeftColumn < 0) return -1;

        auto it = validStarts.upper_bound(maxLeftColumn);
        if (it == validStarts.begin()) return -1;
        --it;

        Coord newReach = min(reach, positions[*it]) + panelLength;
        // The first panel always advances (T >= 1); later ones must too,
        // otherwise we are stuck and no cover exists.
        if (panels > 0 && newReach <= reach) return -1;

        panels++;
        reach = newReach;
        // Also handles n = 1: the single point still needs one panel.
        if (reach >= target) return panels;
    }
}

vector<int> solve(const Input& input) {
    int n = input.columnCount;
    vector<int> columnsUnder = countColumnsUnderPanels(input.positions, input.panelLength);

    vector<vector<int>> startsByCount(n + 1);
    for (int i = 0; i < n; i++) startsByCount[columnsUnder[i]].push_back(i);

    vector<int> answers(n + 1);
    set<int> validStarts;
    for (int k = n; k >= 1; k--) {
        for (int start : startsByCount[k]) validStarts.insert(start);
        answers[k] = minPanelsForK(input.positions, input.panelLength, k, validStarts);
    }
    return answers;
}

void printAnswers(const vector<int>& answers) {
    int n = answers.size() - 1;
    for (int k = 1; k <= n; k++) cout << answers[k] << (k == n ? '\n' : ' ');
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Input input = readInput();
    printAnswers(solve(input));
    return 0;
}
