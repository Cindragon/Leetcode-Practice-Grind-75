class Solution {
public:
    int canBeTypedWords(string text, string brokenLetters) {
        int s[26]={0};
        for(const auto&c:brokenLetters){
            s[c-'a']++;
        }
        int ans=0;
        bool brokenWord=false;
        for(const auto&c:text){
            if(c==' '){
                if(!brokenWord){
                    ans++;
                }
                brokenWord=false;
            }
            else{
                if(s[c-'a']>0){
                    brokenWord=true;
                }
            }
        }
        if(!brokenWord) ans++;  //檢查最後一個字
        return ans;
    }
};
