class TimeMap {
    unordered_map<string, vector<pair<int, string>>> mp;
public:
    TimeMap() {
        
    }
    
    void set(string key, string value, int timestamp) {
        mp[key].push_back({timestamp, value});
    }
    
    string get(string key, int timestamp) {
        if(mp.find(key)==mp.end())  return "";
        auto &iter=mp[key];
        int left=0, right=iter.size()-1;
        string ans="";
        while(left<right){
            int mid=left+(right-left)/2;
            if(iter[mid].first<=timestamp){
                ans=iter[mid].second;
                left=mid+1; // 繼續往右找更接近 timestamp 的
            }
            else{
                right=mid;
            }
        }
        if(iter[left].first <= timestamp)   ans = iter[left].second;
        return ans;
    }
};

/**
 * Your TimeMap object will be instantiated and called as such:
 * TimeMap* obj = new TimeMap();
 * obj->set(key,value,timestamp);
 * string param_2 = obj->get(key,timestamp);
 */
