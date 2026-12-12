#include <vector>
#include <string>
#include <utility>
#include "nqueens.h"

using namespace std;

typedef unsigned long long u64;

struct Bits {
    u64 w[3];
    bool has(int y) const { return (w[y >> 6] >> (y & 63)) & 1ULL; }
    void clear(int y) { w[y >> 6] &= ~(1ULL << (y & 63)); }
};

struct WallSolver {
    int n;
    int off[5];
    vector<int> segOf[4];
    vector<vector<int> > segCells;
    vector<u64> conf;
    vector<int> cnt;
    vector<int> chosen;
    int best;
    vector<vector<pair<int, int> > >* out;

    void dfs(Bits a, int c) {
        for (int g = 0; g < off[2]; g++) cnt[g] = 0;
        bool any = false;
        for (int w = 0; w < 3; w++) {
            u64 m = a.w[w];
            while (m) {
                int y = w * 64 + __builtin_ctzll(m);
                m &= m - 1;
                any = true;
                for (int k = 0; k < 2; k++) cnt[segOf[k][y]]++;
            }
        }

        if (!any) {
            if (c < best) return;
            if (c > best) { best = c; out->clear(); }
            vector<pair<int, int> > board;
            board.reserve(chosen.size());
            for (size_t t = 0; t < chosen.size(); t++)
                board.push_back(make_pair(chosen[t] / n, chosen[t] % n));
            out->push_back(board);
            return;
        }

        int ub = 1 << 30, pick = -1, pc = 1 << 30;
        for (int k = 0; k < 2; k++) {
            int num = 0;
            for (int g = off[k]; g < off[k + 1]; g++) {
                if (cnt[g] == 0) continue;
                num++;
                if (cnt[g] < pc) { pc = cnt[g]; pick = g; }
            }
            if (num < ub) ub = num;
        }
        if (c + ub < best) return;

        int L[32];
        int m = 0;
        const vector<int>& cs = segCells[pick];
        for (size_t t = 0; t < cs.size(); t++)
            if (a.has(cs[t])) L[m++] = cs[t];

        for (int j = 0; j < m; j++) {
            int y = L[j];
            Bits b;
            for (int w = 0; w < 3; w++) b.w[w] = a.w[w] & ~conf[y * 3 + w];
            chosen.push_back(y);
            dfs(b, c + 1);
            chosen.pop_back();
            a.clear(y);
        }
        dfs(a, c);
    }
};

vector<vector<pair<int, int> > > solveWalled(int n, const vector<string>& grid) {
    vector<vector<pair<int, int> > > result;
    if (n <= 0 || n > 13) return result;

    WallSolver s;
    s.n = n;
    s.best = 0;
    s.out = &result;
    for (int k = 0; k < 4; k++) s.segOf[k].assign(n * n, -1);

    vector<vector<int> > local[4];
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] == 'W') continue;
            int id = r * n + c;
            int pr[4] = {r, r - 1, r - 1, r - 1};
            int pc[4] = {c - 1, c, c - 1, c + 1};
            for (int k = 0; k < 4; k++) {
                int sg;
                if (pr[k] >= 0 && pc[k] >= 0 && pc[k] < n && grid[pr[k]][pc[k]] != 'W') {
                    sg = s.segOf[k][pr[k] * n + pc[k]];
                } else {
                    sg = (int)local[k].size();
                    local[k].push_back(vector<int>());
                }
                s.segOf[k][id] = sg;
                local[k][sg].push_back(id);
            }
        }
    }
    s.off[0] = 0;
    for (int k = 0; k < 4; k++) s.off[k + 1] = s.off[k] + (int)local[k].size();
    for (int k = 0; k < 4; k++) {
        for (size_t g = 0; g < local[k].size(); g++) s.segCells.push_back(local[k][g]);
        for (int y = 0; y < n * n; y++)
            if (s.segOf[k][y] >= 0) s.segOf[k][y] += s.off[k];
    }
    s.cnt.assign(s.off[2], 0);

    s.conf.assign(n * n * 3, 0);
    Bits all;
    all.w[0] = all.w[1] = all.w[2] = 0;
    for (int y = 0; y < n * n; y++) {
        if (s.segOf[0][y] < 0) continue;
        all.w[y >> 6] |= 1ULL << (y & 63);
        for (int k = 0; k < 4; k++) {
            const vector<int>& cs = s.segCells[s.segOf[k][y]];
            for (size_t t = 0; t < cs.size(); t++)
                s.conf[y * 3 + (cs[t] >> 6)] |= 1ULL << (cs[t] & 63);
        }
    }

    s.dfs(all, 0);
    return result;
}