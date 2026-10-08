class Solution {
public:
    string removeOuterParentheses(string s) {
        string ans="";
        int depth=0;
        for(int i=0;i<s.size();i++){
            if(s[i]=='('){
                if(depth!=0){
                    ans+=s[i];
                }
                depth++;
            }
            else if(s[i]==')'){
                depth--;
                if(depth!=0){
                    ans+=s[i];
                }
            }
        }
        return ans;
    }
};

// Synced seamlessly with LeetHub Pro
// Pro features: https://bit.ly/leethubpro | Free version: https://bit.ly/leethubv4
// Get it here: https://chromewebstore.google.com/detail/bcilpkkbokcopmabingnndookdogmbna
