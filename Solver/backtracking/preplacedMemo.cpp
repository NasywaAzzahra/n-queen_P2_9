#include <cstdlib>
#include <vector>
#include "nqueens.h"

std::vector<std::vector<int>> solvePreplaced(int n, const std::vector<std::pair<int, int>>& preplaced) {
  std::vector<std::vector<int>> ans;
  if (n <= 0 || n > 12) return ans;
  std::vector<int> cols(n, -1);
  unsigned usedCols=0, diagA=0, diagB=0;
  for (const auto& q : preplaced) {
    int r=q.first, c=q.second;
    if (r<0 || r>=n || c<0 || c>=n || cols[r]!=-1) return ans;
    unsigned cb=1u<<c, a=1u<<(r+c), b=1u<<(r-c+n-1);
    if ((usedCols&cb) || (diagA&a) || (diagB&b)) return ans;
    cols[r]=c; usedCols|=cb; diagA|=a; diagB|=b;
  }
  auto dfs = [&](auto&& self, int row, unsigned uc, unsigned da, unsigned db) -> void {
    while (row<n && cols[row]!=-1) ++row;
    if (row==n) { ans.push_back(cols); return; }
    for (int c=0;c<n;++c) {
      unsigned cb=1u<<c, a=1u<<(row+c), b=1u<<(row-c+n-1);
      if ((uc&cb)||(da&a)||(db&b)) continue;
      cols[row]=c; self(self,row+1,uc|cb,da|a,db|b); cols[row]=-1;
    }
  };
  dfs(dfs,0,usedCols,diagA,diagB);
  return ans;
}
