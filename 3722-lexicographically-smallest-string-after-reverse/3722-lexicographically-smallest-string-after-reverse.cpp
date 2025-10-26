class Solution {
public:
    string lexSmallest(string s) {
        string ans=s;
        for(int i=1;i<=s.size();i++){
            string temp1=s;
            reverse(temp1.begin(), temp1.begin()+i);
            if(temp1<ans)   ans=temp1;
            string temp2=s;
            reverse(temp2.end()-i, temp2.end());
            if(temp2<ans)   ans=temp2;
        }
        return ans;
    }
};
