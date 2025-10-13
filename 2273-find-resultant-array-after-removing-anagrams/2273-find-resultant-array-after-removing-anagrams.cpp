class Solution {
public:
    vector<string> removeAnagrams(vector<string>& words) {
        vector<string> ans;
        unordered_map<char, int> mp;
        for(const auto&w:words){
            unordered_map<char, int> freq;
            for(const auto&c:w){
                freq[c-'a']++;
            }
            if(freq!=mp){
                ans.push_back(w);
                mp=freq;
            }
        }
        return ans;
    }
};
