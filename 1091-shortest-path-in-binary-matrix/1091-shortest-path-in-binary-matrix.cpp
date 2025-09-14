class Solution {
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int n=grid.size();
        queue<pair<int, int>>q;
        vector<pair<int, int>> dirs{
            {0, 1}, {1, 1}, {1, 0}, {1, -1},
            {-1, 0}, {-1, -1}, {0, -1}, {-1, 1}
        };
        if(grid[0][0]!=0 || grid[n-1][n-1]!=0)  return -1;
        q.push({0, 0});
        grid[0][0]=1;
        while(!q.empty()){
            auto [x, y]=q.front();
            q.pop();
            int dist=grid[x][y];
            if (x==n-1 && y==n-1) return dist;
            for(const auto&d:dirs){
                int nx=x+d.first;
                int ny=y+d.second;
                if(nx>=0 && nx<n && ny>=0 && ny<n && grid[nx][ny]==0){
                    grid[nx][ny]=dist+1;
                    q.push({nx, ny});
                }
            }
        }
        return -1;
    }
};

/*
用 BFS 的方式來解這道題目
1. 算出陣列長度並設定可以走的方向(8個方向)，並且透過 queue 來儲存每一次可以走的座標
2. 接著先看起點跟終點，若不是 0 就直接回傳 -1(走不到)
3. 接著將起點座標傳入queue 並且將值設為 1(代表要開始走的距離)
4. 在queue 不為 0 的情況下做 BFS 的遍歷
    每次遍歷時取出queue 的座標
    接著將 dist 設為當前座標的值(邊走邊 +1)
    若是走到終點就直接回傳 dist，代表走完了
    接下來走 8 個方向，若是當前座標在陣列範圍內且其值為0的話(還沒走過)
    更新其值為 dist + 1，並且將其座標再次 push 到 queue 中
5. 最後回傳 -1 (代表沒有路可以走)
*/
