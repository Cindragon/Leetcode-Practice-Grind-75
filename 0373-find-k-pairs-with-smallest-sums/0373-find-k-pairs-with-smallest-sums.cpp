class Solution {
public:
    vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) {
        vector<vector<int>> ans;
        auto cmp=[](const vector<int>&v1, const vector<int>&v2){
            return v1[0]+v1[1]>v2[0]+v2[1];
        };
        priority_queue<vector<int>, vector<vector<int>>, decltype(cmp)> pq(cmp);
        for(int i=0;i<nums1.size() && i<k;i++){
            pq.push({nums1[i], nums2[0], 0});
        }
        while(k>0 && !pq.empty()){
            auto curr=pq.top();
            pq.pop();
            k--;
            ans.push_back({curr[0], curr[1]});
            int idx2=curr[2];
            if (idx2+1<nums2.size()) {
                pq.push({curr[0], nums2[idx2 + 1], idx2 + 1});
            }

        }
        return ans;
    }
};

/*
運用 priority_queue的特性，建立一個小頂堆，讓和比較小的組合排到前面去
1. 一開始的時候先將 nums1[i] 跟 nums2[0] 的組合加入pq(並且儲存目前 nums2 的索引值：0)
2. 接著在 k>0 並且 pq 不為空的情況下，將其元素取出來，並且存入 ans 中
而且在 idx2 值比 nums2.size()-1 小的情況下，
持續將 curr[0](當前的 nums1[i]) 與 nums2[idx+1] 的組合 push 進 pq 中
3. 最後在 k = 0 的時候，ans 中所留下的便是前 k 個和最小的組合
*/
