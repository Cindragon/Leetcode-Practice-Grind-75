class Solution {
private:
    vector<int> segTree;
    int n;
    void updateTree(int idx, int l, int r, int pos){
        if(l==r){
            segTree[idx]+=1;
            return;
        }
        int mid=l+(r-l)/2;
        if(pos<=mid){
            updateTree(idx*2+1, l, mid, pos);
        }
        else{
            updateTree(idx*2+2, mid+1, r, pos);
        }
        segTree[idx]=segTree[idx*2+1]+segTree[idx*2+2];
    }
    int queryTree(int idx, int l, int r, int ql, int qr){
        if(qr<l || ql>r)    return 0;
        if(ql<=l && r<=qr)  return segTree[idx];
        int mid=l+(r-l)/2;
        return queryTree(idx*2+1, l, mid, ql, qr)
        +queryTree(idx*2+2, mid+1, r, ql, qr);
    }
public:
    vector<int> countSmaller(vector<int>& nums) {
        vector<int> ans(nums.size());
        if(nums.empty())    return ans;
        vector<int> sorted=nums;
        sort(sorted.begin(), sorted.end());
        unordered_map<int, int> mp;
        int count=0;
        for(const auto&num:sorted){
            if(mp.count(num)==0)   mp[num]=count++;
        } 
        n=count;
        segTree.resize(4*n, 0);

        for(int i=nums.size()-1;i>=0;--i){
            int pos=mp[nums[i]];
            if(pos>0)
                ans[i]=queryTree(0, 0, n-1, 0, pos-1);
            else
                ans[i]=0;
            updateTree(0, 0, n-1, pos);
        }
        return ans;
    }
};
