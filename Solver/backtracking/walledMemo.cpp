#include <vector>
#include <string>
#include <utility>
#include "nqueens.h"

using namespace std;

struct WallSolver {
    int n;
    int off[5];
    vector<int> segOf[4];
    vector<vector<int> > segCells;
    vector<int> blocked;
    vector<int> cnt;
    int best;
    vector<int> chosen;
    vector<vector<pair<int, int> > >* out;

    void toggle(int y, int delta) {
        for (int k = 0; k < 4; k++) {
            const vector<int>& cs = segCells[segOf[k][y]];
            for (size_t t = 0; t < cs.size(); t++) blocked[cs[t]] += delta;
        }
    }

    void dfs(int c) {
        int total = off[4];
        for (int g = 0; g < total; g++) cnt[g] = 0;
        bool any = false;
        int cells = n * n;
        for (int y = 0; y < cells; y++) {
            if (segOf[0][y] < 0 || blocked[y]) continue;
            any = true;
            for (int k = 0; k < 4; k++) cnt[segOf[k][y]]++;
        }
        if (!any) {
            if (c < best) return;
            if (c > best) {
                best = c;
                out->clear();
            }
            vector<pair<int, int> > board;
            board.reserve(chosen.size());
            for (size_t t = 0; t < chosen.size(); t++)
                board.push_back(make_pair(chosen[t] / n, chosen[t] % n));
            out->push_back(board);
            return;
        }

        int ub = 1 << 30, pick = -1, pc = 1 << 30;
        for (int k = 0; k < 4; k++) {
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
        for (size_t t = 0; t < cs.size() && m < 32; t++)
            if (!blocked[cs[t]]) L[m++] = cs[t];

        for (int j = 0; j < m; j++) {
            int y = L[j];
            chosen.push_back(y);
            toggle(y, 1);
            dfs(c + 1);
            toggle(y, -1);
            chosen.pop_back();
            blocked[y]++;
        }
        dfs(c);
        for (int j = 0; j < m; j++) blocked[L[j]]--;
    }
};

vector<vector<pair<int, int> > > solveWalled(int n, const vector<string>& grid) {
    vector<vector<pair<int, int> > > result;
    if (n <= 0) return result;

    WallSolver s;
    s.n = n;
    s.best = 0;
    s.out = &result;
    s.blocked.assign(n * n, 0);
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
    s.cnt.assign(s.off[4], 0);

    s.dfs(0);
    return result;
}