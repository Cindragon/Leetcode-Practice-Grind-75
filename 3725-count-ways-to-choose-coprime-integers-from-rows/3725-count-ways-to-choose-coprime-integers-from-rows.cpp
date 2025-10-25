class Solution {
private:
    int gcd(int a,int b){
        while(b){
            int t=b;
            b=a%b;
            a=t;
        }
        return a;
    }
public:
    int countCoprime(vector<vector<int>>& mat) {
        const int MOD = 1e9+7;
        vector<unordered_map<int,long long>> dp(2);

        dp[0].clear();
        for(int x : mat[0]) dp[0][x]++;

        int cur = 0, next = 1;
        for(int i=1;i<mat.size();++i){
            dp[next].clear();
            for(auto &[g,val] : dp[cur]){
                for(int x : mat[i]){
                    int ng = gcd(g,x);
                    dp[next][ng] = (dp[next][ng]+val)%MOD;
                }
            }
            swap(cur,next);
        }

        return dp[cur][1]%MOD;
    }
};
