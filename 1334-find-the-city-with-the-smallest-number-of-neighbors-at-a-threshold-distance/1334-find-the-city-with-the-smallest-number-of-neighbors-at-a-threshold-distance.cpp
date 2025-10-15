class Solution {
private:
    int djikstra(int& n, int src, vector<vector<pair<int, int>>>& adj, int&t){
        vector<int> dist(n, INT_MAX);
        dist[src]=0;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
        pq.push({0, src});
        while(!pq.empty()){
            int d=pq.top().first;
            int nextC=pq.top().second;
            pq.pop();
            for(const auto&c:adj[nextC]){
                int nd=d+c.second;
                if(nd<dist[c.first]){
                    dist[c.first]=nd;
                    pq.push({nd, c.first});
                }
            }
        }
        int c=0;
        for(const auto&it:dist){
            if(it<=t)   c++;
        }
        return c;
    }
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        int dist=INT_MAX;
        int city=-1;
        vector<vector<pair<int, int>>> adj(n);
        for(const auto&e:edges){
            adj[e[0]].push_back({e[1], e[2]});
            adj[e[1]].push_back({e[0], e[2]});
        }
        for(int i=0;i<n;++i){
            if(djikstra(n, i, adj, distanceThreshold)<=dist){
                dist=djikstra(n, i, adj, distanceThreshold);
                city=i;
            }
        }
        return city;
    }
};
