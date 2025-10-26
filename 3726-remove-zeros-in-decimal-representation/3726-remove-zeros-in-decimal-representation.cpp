class Solution {
public:
    long long removeZeros(long long n) {
        string temp=to_string(n);
        string ans="";
        for(const auto&c:temp){
            if(c=='0')  continue;
            ans+=c;
        }
        return stoll(ans);
    }
};
