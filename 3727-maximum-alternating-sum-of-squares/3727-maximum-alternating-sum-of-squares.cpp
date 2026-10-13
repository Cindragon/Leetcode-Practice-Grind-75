class Solution {
public:
    long long maxAlternatingSum(vector<int>& nums) {
        for(int i=0;i<nums.size();i++){
            nums[i]=nums[i]*nums[i];
        }
        sort(nums.begin(), nums.end());
        vector<int> v;
        long long ans=0;
        int left=0, right=nums.size()-1;
        while(left<right){
            v.push_back(nums[right--]);
            v.push_back(nums[left++]);
        }
        if(nums.size()&1)   v.push_back(nums[nums.size()/2]);
        for(int i=0;i<nums.size();i++){
            if(i&1)  ans-=v[i];
            else ans+=v[i];
        }
        return ans;
    }
};

// Synced seamlessly with LeetHub Pro
// Pro features: https://bit.ly/leethubpro | Free version: https://bit.ly/leethubv4
// Get it here: https://chromewebstore.google.com/detail/bcilpkkbokcopmabingnndookdogmbna
