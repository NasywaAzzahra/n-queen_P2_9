#include <vector>
#include <string>
#include "nqueens.h"

using namespace std;

struct HoleSolver {
    int n;
    unsigned full;
    vector<unsigned> freeMask;
    vector<int> cur;
    vector<vector<int>>* out;

    void place(int row, unsigned cols, unsigned d1, unsigned d2) {
        unsigned avail = full & ~(cols | d1 | d2) & freeMask[row];
        if (row == n - 1) {
            if (avail) {
                cur[row] = __builtin_ctz(avail);
                out->push_back(cur);
            }
            return;
        }
        while (avail) {
            unsigned bit = avail & (~avail + 1);
            avail ^= bit;
            cur[row] = __builtin_ctz(bit);
            place(row + 1, cols | bit, ((d1 | bit) << 1) & full, (d2 | bit) >> 1);
        }
    }
};

vector<vector<int>> solveHoles(int n, const vector<string>& grid) {
    vector<vector<int>> solutions;
    if (n <= 0 || n > 12 || (int)grid.size() != n) return solutions;
    for (const string& row : grid) {
        if ((int)row.size() != n) return solutions;
    }

    HoleSolver s;
    s.n = n;
    s.full = (1u << n) - 1;
    s.freeMask.assign(n, 0);
    s.cur.assign(n, 0);
    s.out = &solutions;

    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] != 'H') s.freeMask[r] |= 1u << c;
        }
        if (s.freeMask[r] == 0) return solutions;
    }

    s.place(0, 0, 0, 0);
    return solutions;
}