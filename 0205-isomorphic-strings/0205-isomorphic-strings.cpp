class Solution {
public:
    bool isIsomorphic(string s, string t) {
        if(s.size()!=t.size())  return false;
        int n=s.size();
        unordered_map<char, char> m1, m2;
        for(int i=0;i<n;i++){
            char a=s[i], b=t[i];
            if(m1.count(a) && m1[a]!=b)   return false;
            if(m2.count(b) && m2[b]!=a)   return false;
            m1[a]=b;
            m2[b]=a;
        }
        return true;
    }
};

// Synced seamlessly with LeetHub Pro
// Pro features: https://bit.ly/leethubpro | Free version: https://bit.ly/leethubv4
// Get it here: https://chromewebstore.google.com/detail/bcilpkkbokcopmabingnndookdogmbna
