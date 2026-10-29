class Solution {
public:
    bool wordPattern(string pattern, string s) {
        vector<string> words;
        string temp="";
        for(const auto&c:s){
            if(c==' '){
                words.push_back(temp);
                temp="";
            }
            else{
                temp+=c;
            }
        }
        words.push_back(temp); // 最後一個單字沒有空白

        if(pattern.size()!=words.size())    return false;
        
        unordered_map<char, string> mp1;
        unordered_map<string, char> mp2;
        for(int i=0;i<pattern.size();i++){
            char a=pattern[i];
            string curr=words[i];
            if(mp1.count(a) && mp1[a]!=curr)  return false;
            if(mp2.count(curr) && mp2[curr]!=a)   return false;
            mp1[a]=curr;
            mp2[curr]=a;
        }
        return true;
    }
};

// Synced seamlessly with LeetHub Pro
// Pro features: https://bit.ly/leethubpro | Free version: https://bit.ly/leethubv4
// Get it here: https://chromewebstore.google.com/detail/bcilpkkbokcopmabingnndookdogmbna
