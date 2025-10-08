class Solution {
private:
    const vector<pair<int, string>> v{
        {1000, "M"}, {900, "CM"}, {500, "D"}, {400, "CD"}, {100, "C"},
        {90, "XC"}, {50, "L"}, {40, "XL"}, {10, "X"}, {9, "IX"},
        {5, "V"}, {4, "IV"}, {1, "I"}
    };
public:
    string intToRoman(int num) {
        string ans;
        for(const auto&[value, symbol]:v){
            if(num==0)    break;
            while(num>=value){
                ans+=symbol;
                num-=value;
            }
        }
        return ans;
    }
};

/*
用 vector 儲存數字跟字串的對應值，只要關注1、5、9、10 倍數的代表數字就好
在遍歷整個 vector 陣列的過程中，只要目前 num >=value，那就直接加上字串，並且將 num 減去 value
最後回傳 ans 字串即可
*/
