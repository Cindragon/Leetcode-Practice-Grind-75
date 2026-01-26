class Solution {
public:
    vector<vector<int>> minimumAbsDifference(vector<int>& arr) {
        sort(arr.begin(), arr.end());
        int diff=abs(arr[1]-arr[0]);
        vector<vector<int>> ans;
        for(int i=1;i<arr.size();i++){
            if(abs(arr[i]-arr[i-1])<diff){
                ans.clear();
                diff=abs(arr[i-1]-arr[i]);
                ans.push_back({arr[i-1], arr[i]});
            }
            else if(abs(arr[i]-arr[i-1])==diff){
                ans.push_back({arr[i-1], arr[i]});
            }
        }
        return ans;
    }
};
