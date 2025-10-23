class Solution {
private:
    struct Tree{
        int m;
        vector<int> arr;
        unordered_map<long long, int> mp;
        Tree(set<long long>& st){
            int n=st.size();
            m = 1;
            while (m < n) m <<= 1;
            arr.assign(m << 1, 0);
            int i=0;
            for(const auto&item:st){
                mp[item]=i++;
            }
        }
        int query(long long left, long long right){
            int p=mp[left]+m;
            int q=mp[right]+m;
            int cnt=0;
            while(p<=q){
                if(p&1){
                    cnt+=arr[p++];
                }
                if(!(q&1)){
                    cnt+=arr[q--];
                }
                p>>=1;
                q>>=1;
            }
            return cnt;
        }
        void insert(long long prefix){
            int idx=mp[prefix]+m;
            while(idx>0){
                arr[idx]++;
                idx>>=1;
            }
        }
    };
public:
    int countRangeSum(vector<int>& nums, int lower, int upper) {
        int n=nums.size();
        vector<long long> prefix(n+1, 0L);
        for(int i=0;i<n;++i){
            prefix[i+1]=prefix[i]+nums[i]; //cnt=root->query(sum-upper, sum-lower)
            //sum-upper <= prefix[i] <= sum-lower
        }
        set<long long> st;
        for(const auto&pre:prefix){
            st.insert(pre);
            st.insert(pre-upper);
            st.insert(pre-lower);
        }
        Tree* root =new Tree(st);
        int res=0;
        for(int i=0;i<prefix.size();++i){
            res+=root->query(prefix[i]-upper, prefix[i]-lower);
            root->insert(prefix[i]);
        } //O(nlogK)~O(nlogn)
        return res;
    }
};
