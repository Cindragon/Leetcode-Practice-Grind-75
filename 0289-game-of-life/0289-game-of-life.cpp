class Solution {
private:
    int m, n;
    vector<int> dir{1, 0, -1, 0, 1, -1, -1, 1};
public:
    int getLiveNeighbor(vector<vector<int>>&curr, int x, int y){
        int liveNeighbor=0;
        for(int i=0;i<8;i++){
            int nx=x+dir[i];
            int ny=y+dir[(i+1)%8];
            if(nx<0 ||nx>=m||ny<0||ny>=n)   continue;
            if(curr[nx][ny]==1||curr[nx][ny]==3){
                liveNeighbor++;
            }
        }
        return liveNeighbor;
    }
    void gameOfLife(vector<vector<int>>& board) {
        m=board.size();
        n=board[0].size();
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                int ln=getLiveNeighbor(board, i, j);
                if(board[i][j]==0){
                    if(ln==3)   board[i][j]=2;
                }
                else if(board[i][j]==1){
                    if(ln<2||ln>3){
                        board[i][j]=3;
                    }
                }
            }
        }
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                if(board[i][j]==2)  board[i][j]=1;
                else if(board[i][j]==3) board[i][j]=0;
            }
        }
    }
};
/*
2:newly alive, 3:newly dead
*/

// Synced seamlessly with LeetHub Pro
// Pro features: https://bit.ly/leethubpro | Free version: https://bit.ly/leethubv4
// Get it here: https://chromewebstore.google.com/detail/bcilpkkbokcopmabingnndookdogmbna
