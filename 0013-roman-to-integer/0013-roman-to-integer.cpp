class Solution {
private:
    unordered_map<char, int> mp={
        {'I',1}, {'V',5}, {'X',10}, {'L',50}, {'C',100}, {'D',500}, {'M',1000}
    };
public:
    int romanToInt(string s) {
        int ans=0;
        for(int i=0;i<s.size();++i){
            if(i+1<s.size() && mp[s[i]]<mp[s[i+1]]){    //小數字在大數字左邊(直接減)
                ans-=mp[s[i]];
            }
            else{   //其他情況直接加
                ans+=mp[s[i]];
            }
        }
        return ans;
    }
};
/*
用 unordered_map 來儲存所有字符代表的值
並且再不超過字串長度時，判斷是否為2位數的羅馬數字
並且將結果進行加總
*/
