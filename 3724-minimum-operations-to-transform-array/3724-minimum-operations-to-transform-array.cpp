class Solution {
public:
    long long minOperations(vector<int>& nums1, vector<int>& nums2) {
        long long ans=0;
        int minidiff=INT_MAX;
        for(int i=0;i<nums1.size();++i){
            if(nums2.back()>=nums2[i] && nums2.back()<=nums1[i])    minidiff=1;
            else if(nums2.back()<=nums2[i] && nums2.back()>=nums1[i])   minidiff=1;
            else{
                minidiff=min({minidiff, abs(nums2[i]-nums2.back())+1, abs(nums1[i]-nums2.back())+1});
                //minidiff, 從 nums2的數字中產生nums2.back() 的操作次數, 以及從nums1的數字中產生nums2.back()的操作次數
            }
        }
        ans+=minidiff;
        for(int i=0;i<nums1.size();++i){
            ans+=abs(nums1[i]-nums2[i]);
        }
        return ans;
    }
};
