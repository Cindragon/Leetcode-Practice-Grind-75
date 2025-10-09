class Solution {
public:
    const int MOD = 1e9+7;
    int countPalindromicSubsequences(string s) {
        int n=s.size();
        vector<vector<long long>> dp(n, vector<long long>(n, 0));
        for(int i=0;i<n;++i){
            dp[i][i]=1;
        }
        for(int len=2;len<=n;++len){    //長度 2 的子序列開始推到長度 n
            for(int i=0;i+len-1<n;++i){
                int j=i+len-1; 
                if(s[i]==s[j]){
                    int left=i+1;
                    int right=j-1;
                    // 找中間與 s[i] 相同的字元
                    while(left<=right && s[left]!=s[i])     left++;
                    // 找中間與 s[j] 相同的字元
                    while(left<=right && s[right]!=s[j])    right--;
                    if(left>right){
                        dp[i][j]=dp[i+1][j-1]*2+2;
                    }
                    else if(left==right){
                        dp[i][j]=dp[i+1][j-1]*2+1;
                    }
                    else{
                        dp[i][j]=dp[i+1][j-1]*2-dp[left+1][right-1];
                    }
                }
                else{
                    dp[i][j]=dp[i][j-1]+dp[i+1][j]-dp[i+1][j-1];
                }
                dp[i][j]=(dp[i][j]%MOD+MOD)%MOD;
            }
        }
        return dp[0][n-1];
    }
};

/*
dp數組定義：
    dp[i][j] = 字串 s[i..j] 可以組成的不同回文子序列數量
初始化：
    dp[i][i] = 1 （單個字母本身就是回文）

遞推公式：
    j-1 j
  i
  i+1  
1. 頭尾字元相同 (s[i] == s[j])：
    - 檢查中間區間是否有與頭尾相同的字元，避免重複計算：
        left = i+1, right = j-1
        while(left <= right && s[left] != s[i]) left++
        while(left <= right && s[right] != s[j]) right--
    - 三種情況：
        a) left > right（中間沒有相同字元）：
            dp[i][j] = dp[i+1][j-1]*2 + 2
            s = "aba", i=0, j=2，中間 dp[1][1] = "b" → 1 
            dp[0][2] = 1*2 + 2 = 4，回文子序列: "a", "b", "aa", "aba"
            // 中間回文翻倍 + 頭尾單獨組成的兩個新回文
        b) left == right（中間只有一個相同字元）：
            dp[i][j] = dp[i+1][j-1]*2 + 1
            // 中間回文翻倍 + 新回文由唯一中間字元加頭尾組成
        c) left < right（中間有多個相同字元）：
            dp[i][j] = dp[i+1][j-1]*2 - dp[left+1][right-1]
            // 中間回文翻倍，扣掉重複的部分

2. 頭尾字元不同 (s[i] != s[j])：
    dp[i][j] = dp[i+1][j] + dp[i][j-1] - dp[i+1][j-1]
    // 合併左區間和右區間，扣掉重複部分

3. 防負數：
    dp[i][j] = (dp[i][j] % MOD + MOD) % MOD

遍歷順序：
    - 按子字串長度 len 從 2 到 n
    - i 從 0 開始，只要 i+len-1 < n
    - j = i + len - 1
*/
