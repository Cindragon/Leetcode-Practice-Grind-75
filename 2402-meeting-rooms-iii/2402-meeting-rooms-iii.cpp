class Solution {
public:
    int mostBooked(int n, vector<vector<int>>& meetings) {
        sort(meetings.begin(), meetings.end());
        priority_queue<int, vector<int>, greater<int>> available; //avaliable room
        for(int i=0;i<n;++i)    available.push(i);
        priority_queue<pair<long long, int>,  vector<pair<long long, int>>, greater<>> used; //endtime, roomnumber
        vector<int> count(n, 0); // count[n] = meetings schedule
        for(const auto&m:meetings){
            long long start=m[0], end=m[1];
            while(!used.empty() && start>=used.top().first){ //some meeting is over
                available.push(used.top().second);
                used.pop();
            }
            if(!available.empty()){ // room for meeting
                int room=available.top();
                available.pop();
                used.push({end, room});
                count[room]++;
            }
            else{ //there is no room for meeting
                auto [t, room] = used.top();
                used.pop();
                used.push({t+end-start, room});
                count[room]++;
            }
        }
        int ans=0;
        for(int i=1;i<n;++i){
            if(count[i]>count[ans])    ans=i;
        }
        return ans;
    }
};

/*
這題要用到 Heap 的方式來解決
首先將所有會議依據時間排序，並且創立兩個 min heap，
其中一個用來儲存可以用的會議室編號(avaliable)，另一個則是用來儲存會議結束時間以及會議室編號(used)
再來則是 count 陣列來儲存每個房間辦了幾場會議
接著遍歷所有會議時間
 1. 如果 used 不為空且start time >= used.top().first，代表這個會議可以被排入，因此 avaliable 加入目前的會議室編號，然後 used.pop()
 2. 若是 avaliable 不為空，代表有房間可以用，將最小的房間編號 pop 出來，並且將結束時間跟number push 進 used 陣列，並且將count[room]++
 3. 若是沒有房間可以開會，那就要等待結束時間最早的會議室(used.top())，將其 pop 出來後，加入新的結束時間以及其房間編號
 4. 最後找到編號最小且辦過最多場會議的會議室編號
*/
