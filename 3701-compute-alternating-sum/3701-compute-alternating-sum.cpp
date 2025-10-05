class Solution {
public:
    int alternatingSum(vector<int>& nums) {
        if(nums.size()==1) return nums[0];
        int ans=0;
        for(int i=0;i<nums.size();++i){
            if(i%2==0){
                ans+=nums[i];
            }
            else{
                ans-=nums[i];
            }
        }
        return ans;
    }
};
