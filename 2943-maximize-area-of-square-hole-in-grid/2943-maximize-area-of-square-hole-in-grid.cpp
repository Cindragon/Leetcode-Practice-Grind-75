class Solution {
public:
    int maximizeSquareHoleArea(int n, int m, vector<int>& hBars, vector<int>& vBars) {
        sort(hBars.begin(), hBars.end());
        sort(vBars.begin(), vBars.end());
        int MaxH=1, MaxV=1, curr=1;
        for(int i=1;i<hBars.size();++i){
            if(hBars[i]==hBars[i-1]+1){
                curr++;
            }
            else{
                curr=1;
            }
            MaxH=max(curr, MaxH);
        }
        curr=1;
        for(int i=1;i<vBars.size();++i){
            if(vBars[i]==vBars[i-1]+1){
                curr++;
            }
            else{
                curr=1;
            }
            MaxV=max(curr, MaxV);
        }
        int Len=min(MaxH+1, MaxV+1);
        return Len*Len;
    }
};

/*
這題的重點在於要移除的邊必須要是連續的，才能組成最大的長度
如果不連貫的話就沒辦法形成同一個正方形
因此，先將 vBars 跟 hBars 做排序，並開始遍歷兩個陣列
找到相差為 1 的數字就將 curr+1
最後正方形邊長會是 min(MaxH+1, MaxV+1)
回傳相乘的面積大小
*/
