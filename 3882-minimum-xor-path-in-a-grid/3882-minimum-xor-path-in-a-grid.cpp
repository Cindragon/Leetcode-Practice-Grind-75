class Solution {
public:
    int minCost(vector<vector<int>>& grid) {
        int m=grid.size();
        int n=grid[0].size();
        const int K=1024;
        vector<vector<vector<int>>> dp(m, vector<vector<int>>(n, vector<int>(K, 0)));
        dp[0][0][grid[0][0]]=1;
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                if(i==0 && j==0)    continue;
                for(int x=0;x<K;x++){
                    if((i>0 && dp[i-1][j][x]) || (j>0 && dp[i][j-1][x])){
                        dp[i][j][x^grid[i][j]]=1;
                    }
                }
            }
        }
        for(int x=0;x<K;x++){
            if(dp[m-1][n-1][x]) return x;
        }
        return -1;
    }
};

// Synced seamlessly with LeetHub Pro
// Pro features: https://bit.ly/leethubpro | Free version: https://bit.ly/leethubv4
// Get it here: https://chromewebstore.google.com/detail/bcilpkkbokcopmabingnndookdogmbna
