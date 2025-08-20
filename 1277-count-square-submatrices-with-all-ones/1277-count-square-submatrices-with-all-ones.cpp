class Solution {
public:
    int countSquares(vector<vector<int>>& matrix) {
        int m=matrix.size(), n=matrix[0].size();
        int res=0;
        vector<vector<int>> dp(m, vector<int>(n, 0));
        for(int i=m-1;i>=0;i--){
            for(int j=n-1;j>=0;j--){
                if(matrix[i][j]==1){
                    if(i==m-1||j==n-1){
                        dp[i][j]=1;
                    }
                    else{
                        dp[i][j]=1+min({dp[i+1][j], dp[i][j+1], dp[i+1][j+1]});
                    }
                    res+=dp[i][j];
                }
            }
        }
        return res;
    }
};

/*
跟LeetCode 1277一樣，只是變成算最多能有幾個正方形
dp 數組定義：以(i, j)為左上角，最多可以組成 dp[i][j] 個都是 1 的正方形
初始化：將 dp 預設為 0。當 matrix[i][j] == 1 且在最後一行或最後一列時，dp[i][j] = 1
(至少能組成一個正方形)
遞推公式：
    dp[i][j] = 1 + min({dp[i+1][j], dp[i][j+1], dp[i+1][j+1]});
    （取右方、下方、右下方的最小值，再加 1）
遍歷順序：從右下角開始，從下至上，由右至左遍歷
並且在遍歷的同時將所有正方形的個數進行加總，最後回傳
*/
