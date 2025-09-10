class Solution {
public:
    int minimumTeachings(int n, vector<vector<int>>& languages, vector<vector<int>>& friendships) {
        unordered_set<int> userTeach;   // 需要學新語言的使用者集合 (存 index, 0-based)
        int m=languages.size();  //有幾個人
        vector<unordered_set<int>>  langset(m);
        for(int i=0;i<m;i++){
            for(const auto&l:languages[i]){
                langset[i].insert(l);
            }
        }
        for(const auto&f:friendships){
            int u1=f[0]-1;
            int u2=f[1]-1;
            bool canTalk=false;
            for(int l:langset[u1]){
                if(langset[u2].count(l)){
                    canTalk=true;
                    break;
                }
            }
            if(!canTalk){
                userTeach.insert(u1);
                userTeach.insert(u2);
            }
        }
        // 初始化最少要教的人數，最差情況是 userTeach 全部人都要學
        int minPeople=userTeach.size();
        for(int i=1;i<=n;i++){
            int count=0;
            for(const auto&u:userTeach){
                if(!langset[u].count(i)){
                    count++;
                }
            }
            minPeople=min(minPeople, count);
        }
        return minPeople;
    }
};

/*
透過 hash table 的方式來解決這道題目
先遍歷 languages 陣列，將每個人會的語言用 set 儲存起來以方便查找
接著遍歷 friendships，找到無法互相溝通的對象
如果 u1 的語言有在 u2 的語言 set 中(有共同語言)，直接進到下一個迴圈
若是找不到就將使用者加入 userTeach 的 set 中
接著記錄 userTeach 的長度=minPeople，代表各教語言的話至少要教這麼多位。
接著從 1 開始遍歷所有語言，嘗試教每一種語言 (1 ~ n)
   - 計算 userTeach 裡有多少人「不會」這種語言。
   - 這個數字代表如果選擇教這個語言，需要教的人數。
   - 更新 minPeople = min(minPeople, count)。
最後回傳 minPeople
*/
