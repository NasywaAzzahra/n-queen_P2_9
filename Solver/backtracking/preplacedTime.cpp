#include <vector>
#include <utility>
#include "nqueens.h"

using namespace std;

struct PPSolver {
    int n;
    unsigned full;
    bool mirror;
    int fixedCol[32];
    unsigned allowed[32];
    int cur[32];
    vector<vector<int> >* out;

    void emit() {
        out->emplace_back(cur, cur + n);
        if (mirror) {
            out->emplace_back(cur, cur + n);
            vector<int>& m = out->back();
            for (int i = 0; i < n; i++) m[i] = n - 1 - cur[i];
        }
    }

    void place(int row, int left, unsigned cols, unsigned d1, unsigned d2) {
        while (fixedCol[row] >= 0) {
            row++;
            d1 <<= 1;
            d2 >>= 1;
        }
        unsigned avail = ~(cols | d1 | d2) & allowed[row];

        if (left == 1) {
            if (avail) {
                cur[row] = __builtin_ctz(avail);
                emit();
            }
            return;
        }

        while (avail) {
            unsigned bit = avail & (~avail + 1);
            avail ^= bit;
            cur[row] = __builtin_ctz(bit);
            place(row + 1, left - 1, cols | bit, (d1 | bit) << 1, (d2 | bit) >> 1);
        }
    }
};

vector<vector<int> > solvePreplaced(int n, const vector<pair<int, int> >& preplaced) {
    vector<vector<int> > solutions;
    if (n == 1) {
        solutions.push_back(vector<int>(1, 0));
        return solutions;
    }
    if (n < 4 || n > 31) return solutions;

    PPSolver s;
    s.n = n;
    s.full = (1u << n) - 1;
    s.mirror = false;
    s.out = &solutions;
    for (int r = 0; r < n; r++) {
        s.fixedCol[r] = -1;
        s.allowed[r] = s.full;
        s.cur[r] = -1;
    }

    unsigned cols = 0;
    int m = (int)preplaced.size();
    for (int i = 0; i < m; i++) {
        int r = preplaced[i].first, c = preplaced[i].second;
        if (r < 0 || r >= n || c < 0 || c >= n) return solutions;
        if (s.fixedCol[r] >= 0) return solutions;
        if (cols & (1u << c)) return solutions;
        s.fixedCol[r] = c;
        s.cur[r] = c;
        cols |= 1u << c;
    }
    for (int i = 0; i < m; i++) {
        for (int j = i + 1; j < m; j++) {
            int dr = preplaced[i].first - preplaced[j].first;
            int dc = preplaced[i].second - preplaced[j].second;
            if (dr < 0) dr = -dr;
            if (dc < 0) dc = -dc;
            if (dr == dc) return solutions;
        }
    }
    for (int i = 0; i < m; i++) {
        int pr = preplaced[i].first, pc = preplaced[i].second;
        for (int r = 0; r < n; r++) {
            if (r == pr) continue;
            int d = r > pr ? r - pr : pr - r;
            if (pc + d < n) s.allowed[r] &= ~(1u << (pc + d));
            if (pc - d >= 0) s.allowed[r] &= ~(1u << (pc - d));
        }
    }

    int left = n - m;
    if (left == 0) {
        solutions.emplace_back(s.cur, s.cur + n);
        return solutions;
    }

    if (m > 0) {
        s.place(0, left, cols, 0, 0);
        return solutions;
    }

    s.mirror = true;
    for (int c = 0; c < n / 2; c++) {
        s.cur[0] = c;
        s.place(1, n - 1, 1u << c, 2u << c, (1u << c) >> 1);
    }
    if (n & 1) {
        int c = n / 2;
        s.mirror = false;
        s.cur[0] = c;
        s.place(1, n - 1, 1u << c, 2u << c, (1u << c) >> 1);
    }
    return solutions;
}