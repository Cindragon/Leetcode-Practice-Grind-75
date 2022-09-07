class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int i;
        sort(nums.begin(), nums.end());
        if(nums.size()==0){
            return nums[0];
        }
        for(i=0;i<nums.size();i++){
            int count=1;
            while(i<nums.size()-1&&nums[i]==nums[i+1]){
                i++;
                count++;
                }
            if(count==1){
                return nums[i];
                }
            }
        return 0;
    }
};
