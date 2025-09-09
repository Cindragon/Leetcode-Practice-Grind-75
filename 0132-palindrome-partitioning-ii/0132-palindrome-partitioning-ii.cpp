class Solution {
public:
    bool isPalindrome(const string& s, int begin, int end){
        for(int i=begin, j=end;i<=j;i++, j--){
            if(s[i]!=s[j]) return false;   
        }
        return true;
    }
    int minCut(string s) {
        if(s.size()==1) return 0;
        int n=s.size();
        vector<int> dp(n, 0);
        for(int i=0;i<s.size();i++){
            if(isPalindrome(s, 0, i)){
                dp[i]=0;
            }
            else{
                dp[i]=i;
                for(int j=0;j<i;j++){
                    if(isPalindrome(s, j+1, i)){
                        dp[i]=min(dp[i], dp[j]+1);
                    }
                }
            }
        }
        return dp[n-1];
    }
};
