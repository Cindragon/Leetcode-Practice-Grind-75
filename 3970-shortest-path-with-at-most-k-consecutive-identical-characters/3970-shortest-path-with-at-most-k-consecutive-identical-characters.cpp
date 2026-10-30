class Solution {
public:
    int shortestPath(int n, vector<vector<int>>& edges, string labels, int k) {
        if(n==1) return 0;
        vector<vector<pair<int, int>>> graph(n);
        for(const auto&e:edges){
            graph[e[0]].push_back({e[1], e[2]}); //從 e[0] 出發走到 e[1] 的權重是 e[2]
        }

        const int INF=INT_MAX;
        // dist[u][c]: 到達 u 且結尾連續長度為 c 的最小成本
        vector<vector<int>>dist(n, vector<int>(k+1, INF));
        dist[0][1]=0;

        using T=tuple<int, int, int>;
        priority_queue<T, vector<T>, greater<T>>    pq;
        pq.push({0, 0, 1});

        while(!pq.empty()){
            auto[d, u, c]=pq.top();
            pq.pop();
            if(d>dist[u][c])continue;
            if(u==n-1)  return d;
            for(auto&[v, w]:graph[u]){
                int nc=(labels[v]==labels[u])? c+1:1; //字母一樣+1
                if(nc>k)    continue;
                int nd=d+w;
                if(nd<dist[v][nc]){
                    dist[v][nc]=nd;
                    pq.push({nd, v, nc});
                }
            }
        }
        return -1;
    }
};

// Synced seamlessly with LeetHub Pro
// Pro features: https://bit.ly/leethubpro | Free version: https://bit.ly/leethubv4
// Get it here: https://chromewebstore.google.com/detail/bcilpkkbokcopmabingnndookdogmbna
