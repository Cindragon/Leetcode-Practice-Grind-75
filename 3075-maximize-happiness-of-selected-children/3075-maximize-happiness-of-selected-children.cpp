class Solution {
public:
    long long maximumHappinessSum(vector<int>& happiness, int k) {
        long long ans=0;
        int n=happiness.size()-1;
        int count=0;
        sort(happiness.begin(), happiness.end());
        for(int i=0;i<k;++i){
            int num=happiness[n-i]-i;
            if(num>0){
                ans+=num;
            }
        }
        return ans;
    }
};
