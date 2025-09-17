class Solution {
public:
    vector<int> parent;
    int find(int x){
        if(parent[x]!=x){
            parent[x]=find(parent[x]);
        }
        return parent[x];
    }
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n=edges.size();
        parent.resize(n+1);
        for(int i=1;i<=n;i++){
            parent[i]=i;
        }
        for(const auto&edge:edges){
            int u=edge[0], v=edge[1];
            int rootU=find(u), rootV=find(v);
            if(rootU==rootV){
                return edge;
            }
            parent[rootU]=rootV;    // // 讓 rootU 指向 rootV，合併兩個集合
        }
        return {};
    }
};
/*
透過 Union-Find 的方式作路徑壓縮，將每個點的root透過 parent 陣列做更新
1. 首先確認有多少節點，並且 resize parent 陣列
2. 接著從 1 開始初始化 parent 陣列，每個節點的 root 都是 自己
3. 遍歷 edges 陣列，如果兩個點所指向的 root 相等，代表已連通 → 這條邊就是冗餘邊
若不相同，代表 u 和 v 在 不同集合，沒有路徑相通，不會造成還

find 函式：find(x) 會回傳節點 x 所屬集合的「根 (root)」，
就是一路往上找，直到找到 root（自己是老大的人）
*/
