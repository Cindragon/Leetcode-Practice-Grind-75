class Solution {
public:
    int longestSubsequence(vector<int>& nums) {
        vector<int> copy=nums;
        int xorRes=0;
        for(const auto&n:copy){
            xorRes^=n;
        }
        if(xorRes!=0) return nums.size();
        bool hasnonZero=false;
        for(const auto&n:copy){
            if(n!=0){
                hasnonZero=true;
                break;
            }
        }     
        if(hasnonZero) return nums.size()-1;
        return 0;
    }
};
