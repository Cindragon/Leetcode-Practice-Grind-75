class Solution {
public:
    int maxProduct(vector<int>& nums) {
        int prod=1, max_prod=nums[0];
        for(int i=0;i<nums.size();i++){
            prod*=nums[i];
            if(prod==0){
                prod=nums[i];
            }
            if(prod>max_prod){
                max_prod=prod;
            }
            if(max_prod<nums[i]){
                max_prod=nums[i];
            }
        }
        prod=1;
        for(int i=nums.size()-1;i>=0;i--){
            prod*=nums[i];
            if(prod==0){
                prod=nums[i];
            }
            if(prod>max_prod){
                max_prod=prod;
            }
            if(max_prod<nums[i]){
                max_prod=nums[i];
            }
        }
        max_prod=max(prod, max_prod);
        return max_prod;
    }
};
