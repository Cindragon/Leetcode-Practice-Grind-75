class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<vector<pair<int, int>>> adj(n);
        for(const auto&flight:flights){
            adj[flight[0]].push_back({flight[1], flight[2]}); //起點、終點、花費金錢
        }
        queue<pair<int, int>> q;
        q.push({src, 0});
        vector<int> minCost(n, INT_MAX);
        int stops=0;
        while(!q.empty() && stops<=k){
            int size=q.size();
            while(size--){
                auto[curr, cost]=q.front();
                q.pop();
                for(const auto&[neighbor, price]:adj[curr]){
                    if(price+cost<minCost[neighbor]){
                        minCost[neighbor]=price+cost;
                        q.push({neighbor, minCost[neighbor]});
                    }
                }
            }
            stops++;
        }
        return minCost[dst]==INT_MAX ? -1 : minCost[dst];
    }
};
