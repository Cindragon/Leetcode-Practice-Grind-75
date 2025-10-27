class Solution {
public:
    int numberOfBeams(vector<string>& bank) {
        int prev=0;
        int ans=0;
        for(const auto&b:bank){
            int count=0;
            for(const auto&c:b){
                if(c=='1')  count++;
            }
            if(count!=0){
                ans+=prev*count;
                prev=count;
            }
        }
        return ans;
    }
};
