class Solution {
public:
    int totalFruit(vector<int>& fruits) {
        if(fruits.size()==1) return 1;
        unordered_map<int, int> mp; //記錄水果種類跟數量
        int left=0, res=0;
        for(int right=0;right<fruits.size();right++){
            mp[fruits[right]]++;    //加入下一個水果
            // 如果超過兩種水果，縮小左邊界
            while(mp.size()>2){
                mp[fruits[left]]--;
                if(mp[fruits[left]]==0){
                    mp.erase(fruits[left]);
                }
                left++;
            }
            res=max(res, right-left+1);
        }
        return res;
    }
};

/*
這題用滑動窗口的方式來解決
先用 hash 表的 map 來儲存兩種水果的數量
變數 left 為起點，right開始遍歷整個陣列並且儲存水果種類跟數量
每加入一顆水果，如果 map 裡超過兩種水果，就從 left 開始縮小窗口，直到只剩下兩種為止
每次更新最大長度 res，即為答案。
*/
