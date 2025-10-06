class Solution {
public:
    vector<int> majorityElement(vector<int>& nums) {
        if(nums.size()==1)  return nums;
        int n=nums.size();
        vector<int> ans;
        unordered_map<int, int> mp;
        for(const auto&n:nums){
            mp[n]++;
        }
        for(auto iter=mp.begin();iter!=mp.end();iter++){
            if(iter->second> n/3)  ans.push_back(iter->first);
        }
        return ans;
    }
};
