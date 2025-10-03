class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int, int>>> adj(n);
        for(const auto&t:times){
            int curr=t[0]-1;
            int dest=t[1]-1;
            int time=t[2];
            adj[curr].push_back({dest, time});
        }
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>> > pri_que;
        k=k-1;
        vector<int> time(n, INT_MAX);
        time[k]=0;
        pri_que.push({0, k});
        
        while(!pri_que.empty()){
            int currTime=pri_que.top().first;
            int currNode=pri_que.top().second;
            pri_que.pop();
            if(currTime>time[currNode]) continue;
            for(const auto&i:adj[currNode]){
                int nextNode=i.first;
                int delayTime=i.second;
                if(delayTime+currTime<time[nextNode]){
                    time[nextNode]=delayTime+currTime;
                    pri_que.push({delayTime+currTime, nextNode});
                }
            }
        }
        int maxtime = *max_element(time.begin(), time.end());
        return maxtime == INT_MAX ? -1 : maxtime;
    }
};
