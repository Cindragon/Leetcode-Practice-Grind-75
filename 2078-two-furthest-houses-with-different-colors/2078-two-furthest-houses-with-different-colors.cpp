class Solution {
public:
    int maxDistance(vector<int>& colors) {
        int ans=INT_MIN;
        int n=colors.size();
        for(int i=0, j=n-1;i<j;i++){
            if(colors[i]!=colors[j]){
                ans=max(ans, abs(i-j));
            }
        }
        for(int i=n-1, j=0;i>j;i--){
            if(colors[i]!=colors[j]){
                ans=max(ans, abs(i-j));
            }
        }
        return ans;
    }
};
