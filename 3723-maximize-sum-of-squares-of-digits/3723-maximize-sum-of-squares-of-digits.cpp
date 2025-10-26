class Solution {
public:
    string maxSumOfSquares(int num, int sum) {
        if(sum>9*num)   return "";
        int sumcurr=sum;
        string ans="";
        for(int i=num-1;i>=0;--i){
            int value=min(9, sumcurr);
            ans+=char('0'+value);
            sumcurr-=value;
        }
        return ans;
    }
};

/*
要各位數字平方加總最大，那就盡量把 9 放進去，
先用 sumcurr 作為目前的數字加總
接著用 i 進行遍歷(遍歷各位數字)，用 9 去跟目前的sumcurr 比誰最小(value)
(若是sumcurr 比 9 大就改為 9)
ans 則是加上char('0'+value)，sumcurr再減去 value
*/
