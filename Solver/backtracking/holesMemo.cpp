#include <vector>
#include <string>
#include "nqueens.h"

std::vector<std::vector<int>> solveHoles(int n, const std::vector<std::string>& grid) {
  std::vector<std::vector<int>> ans;
  if (n<=0 || n>12 || (int)grid.size()!=n) return ans;
  for (const auto& row:grid) if ((int)row.size()!=n) return ans;
  std::vector<int> cols(n,-1);
  const unsigned full=(1u<<n)-1u;
  auto dfs=[&](auto&& self,int r,unsigned uc,unsigned dl,unsigned dr)->void {
    if(r==n){ans.push_back(cols);return;}
    unsigned avail=full&~(uc|dl|dr);
    while(avail){unsigned bit=avail&(~avail+1u);avail-=bit;int c=__builtin_ctz(bit);
      if(grid[r][c]=='H') continue;
      cols[r]=c;self(self,r+1,uc|bit,((dl|bit)<<1)&full,(dr|bit)>>1);
    }
  };
  dfs(dfs,0,0,0,0);
  return ans;
}
