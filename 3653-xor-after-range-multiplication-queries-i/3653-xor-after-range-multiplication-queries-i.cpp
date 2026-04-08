class Solution {
public:
    const int MOD=1e9+7;
    int xorAfterQueries(vector<int>& nums, vector<vector<int>>& queries) {
        for(const auto &q:queries){
            int begin=q[0];
            int end=q[1];
            int k=q[2];
            int v=q[3];
            int index=begin;
            while(index<=end){
                long long temp=nums[index];
                nums[index]=(temp*v)%MOD;
                index+=k;
            }
        }
        int ans=0;
        for(const auto&n:nums){
            ans^=n;
        }
        return ans;
    }
};
