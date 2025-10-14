class Solution {
public:
    bool hasIncreasingSubarrays(vector<int>& nums, int k) {
        int n=nums.size();
        vector<int> increase(n, 1);
        for(int i=1;i<n;++i){
            if(nums[i]>nums[i-1])  increase[i]=increase[i-1]+1;
        }
        for(int i=k-1;i+k<n;++i){
            if(increase[i]>=k&&increase[i+k]>=k)    return true;
        }
        return false;
    }
};

/*
我們用一個陣列來算各個遞增子陣列的長度(初始化長度為1)
從頭開始遍歷陣列，如果發現有遞增的話，就將長度更新
接著遍歷這個紀錄的陣列，如果目前有相鄰且長度為k的子陣列，就回傳 true 不然就回傳 false
*/
