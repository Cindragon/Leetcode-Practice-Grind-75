class Solution {
public:
    bool isTrionic(vector<int>& nums) {
        int n=nums.size(), i=0;
        while(i+1<n && nums[i]<nums[i+1])   i++;
        if(i==0 || i==n-1)  return false;

        int p=i;
        while(i+1<n && nums[i]>nums[i+1])   i++;
        if(i==p || i==n-1)  return false;

        while(i+1<n && nums[i]<nums[i+1])   i++;
        return i==n-1;
    }
};

/*
需要將一個陣列分成三個部分
先判斷是否為遞增數列
並且要判斷數列長度
再來一樣判斷是否遞減
最後判斷遞增
如果 i!= n-1 就回傳 false
*/
