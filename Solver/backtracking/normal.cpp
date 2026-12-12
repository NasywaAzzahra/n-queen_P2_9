#include <vector>
#include "nqueens.h"

using namespace std;

struct NQSolver {
    int n;
    unsigned full;
    unsigned forb[32];
    int cur[32];
    vector<vector<int> >* out;

    void finish() {
        int inv[32];
        for (int r = 0; r < n; r++) inv[cur[r]] = r;

        int img[7][32];
        int m = n - 1;
        for (int r = 0; r < n; r++) {
            img[0][r] = m - cur[r];        
            img[1][r] = cur[m - r];        
            img[2][r] = m - cur[m - r];    
            img[3][r] = inv[r];            
            img[4][r] = m - inv[r];        
            img[5][r] = inv[m - r];       
            img[6][r] = m - inv[m - r];    
        }

        for (int j = 0; j < 7; j++) {
            for (int r = 0; r < n; r++) {
                if (img[j][r] != cur[r]) {
                    if (img[j][r] < cur[r]) return;
                    break;
                }
            }
        }

        out->emplace_back(cur, cur + n);
        for (int j = 0; j < 7; j++) {
            bool dup = true;
            for (int r = 0; r < n; r++) if (img[j][r] != cur[r]) { dup = false; break; }
            for (int i = 0; i < j && !dup; i++) {
                bool eq = true;
                for (int r = 0; r < n; r++) if (img[j][r] != img[i][r]) { eq = false; break; }
                dup = eq;
            }
            if (!dup) out->emplace_back(img[j], img[j] + n);
        }
    }

    void place(int row, unsigned cols, unsigned d1, unsigned d2) {
        unsigned avail = full & ~(cols | d1 | d2 | forb[row]);

        if (row == n - 3) {
            while (avail) {
                unsigned b1 = avail & (~avail + 1);
                avail ^= b1;
                cur[row] = __builtin_ctz(b1);

                unsigned c1 = cols | b1;
                unsigned e1 = (d1 | b1) << 1;
                unsigned f1 = (d2 | b1) >> 1;
                unsigned a2 = full & ~(c1 | e1 | f1 | forb[row + 1]);

                while (a2) {
                    unsigned b2 = a2 & (~a2 + 1);
                    a2 ^= b2;

                    unsigned rem = full & ~(c1 | b2 | forb[row + 2]);
                    unsigned e2 = (e1 | b2) << 1;
                    unsigned f2 = (f1 | b2) >> 1;
                    rem &= ~(e2 | f2);
                    if (rem) {
                        cur[row + 1] = __builtin_ctz(b2);
                        cur[row + 2] = __builtin_ctz(rem);
                        finish();
                    }
                }
            }
            return;
        }

        while (avail) {
            unsigned bit = avail & (~avail + 1);
            avail ^= bit;
            cur[row] = __builtin_ctz(bit);
            place(row + 1, cols | bit, (d1 | bit) << 1, (d2 | bit) >> 1);
        }
    }
};

vector<vector<int> > solveNQueens(int n) {
    vector<vector<int> > solutions;

    if (n == 1) {
        solutions.push_back(vector<int>(1, 0));
        return solutions;
    }
    if (n < 4 || n > 31) return solutions;

    // Jumlah solusi sudah diketahui, jadi vector luar cukup dialokasikan sekali:
    // tidak ada realokasi/penyalinan saat tumbuh.
    static const int CNT[16] = {0, 1, 0, 0, 2, 10, 4, 40, 92, 352, 724, 2680,
                                14200, 73712, 365596, 2279184};
    if (n < 16) solutions.reserve(CNT[n]);

    NQSolver s;
    s.n = n;
    s.full = (1u << n) - 1;
    s.out = &solutions;

    unsigned edge = 1u | (1u << (n - 1));
    for (int a = 0; a <= (n - 1) / 2; a++) {
        // Larangan: sel tepi yang jaraknya ke sudut kurang dari a.
        unsigned band = 0;
        for (int c = 0; c < a; c++) band |= (1u << c) | (1u << (n - 1 - c));
        for (int r = 0; r < n; r++) {
            if (r == 0 || r == n - 1) s.forb[r] = band;
            else s.forb[r] = (r < a || r > n - 1 - a) ? edge : 0;
        }
        unsigned bit = 1u << a;
        s.cur[0] = a;
        if (a == 0 && n >= 5) {
            // Ratu di sudut (0,0): transposisi tidak mengubah baris 0. Jika ratu baris 1
            // ada di kolom c, kolom 1 tidak boleh terisi di baris 2..c-1 (baris ratu kolom 1
            // harus >= c), kalau tidak, bayangan transposnya lebih kecil secara leksikografis.
            unsigned avail1 = s.full & ~(bit | (bit << 1) | (bit >> 1));
            while (avail1) {
                unsigned b = avail1 & (~avail1 + 1);
                avail1 ^= b;
                int c = __builtin_ctz(b);
                s.cur[1] = c;
                for (int r = 2; r < c; r++) s.forb[r] |= 2u;
                s.place(2, bit | b, ((bit << 1) | b) << 1, ((bit >> 1) | b) >> 1);
                for (int r = 2; r < c; r++) s.forb[r] &= ~2u;
            }
            continue;
        }
        s.place(1, bit, bit << 1, bit >> 1);
    }

    return solutions;
}
