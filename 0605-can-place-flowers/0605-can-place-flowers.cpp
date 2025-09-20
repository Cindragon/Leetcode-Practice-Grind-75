class Solution {
public:
    bool canPlaceFlowers(vector<int>& flowerbed, int n) {
        if(n==0)    return true;
        for(int i=0;i<flowerbed.size();i++){
            if(flowerbed[i]==0){
                int left=(i==0) ? 0 : flowerbed[i-1];
                int right=(i==flowerbed.size()-1) ? 0 : flowerbed[i+1];
                if(left==0 && right==0){
                    flowerbed[i]=1;
                    n--;
                }
                if(n==0)    return true;
            }
        }
        return n<=0; 
    }
};

/*
一樣用 greedy 的方式來解這道題目
從左到右遍歷整個陣列，如果目前位置為 0，且左右皆為 0
將目前位置的值改為 1(種一朵花)，n--
在 n==0 的時候回傳 true，並且判斷 n 是不是小於等於 0
若是大於 0 代表沒辦法把所有的花種完，return false
*/
