class Solution {
public:
    int maxProfit(vector<int>& prices, int fee) {
        int len=prices.size();
        if(len==1) return 0;
        vector<vector<int>> dp(len, vector<int>(2, 0));
        dp[0][0]=-prices[0];    //持有股票
        dp[0][1]=0;     //不持有股票
        for(int i=1;i<len;i++){
            dp[i][0]=max(dp[i-1][0], dp[i-1][1]-prices[i]);
            dp[i][1]=max(dp[i-1][1], dp[i-1][0]+prices[i]-fee);
        }
        return max(dp[len-1][0], dp[len-1][1]);
    }
};

/*
其實就是買賣股票 II 多了手續費
dp[i][1]的遞推公式中，需要再考慮手續費(代表有經過買賣)
最後回傳兩個狀態的最大值
*/
