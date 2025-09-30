class Solution {
    struct TrieNode{
        TrieNode* children[2]={nullptr, nullptr};
    };
    TrieNode* root;
    void insert(int num){
        TrieNode* ptr=root;
        for(int i=31;i>=0;--i){
            int bit=(num>>i)& 1;     // 取得 num 的第 i 位
            if(!ptr->children[bit]){
                ptr->children[bit]=new TrieNode();
            }
            ptr=ptr->children[bit];
        }
    }
    int findMax(int num){
        TrieNode*ptr=root;
        int xorSum=0;
        for(int i=31;i>=0;--i){
            int bit=(num>>i)&1; // 取得 num 的第 i 位
            int opposite=bit^1;
            if(ptr->children[opposite]){
                xorSum|=(1<<i); // XOR 這一位可以設為 1(因為不相同)
                ptr=ptr->children[opposite];
            }
            else{
                ptr=ptr->children[bit];
            }
        }
        return xorSum;
    }

public:
    int findMaximumXOR(vector<int>& nums) {
        root=new TrieNode();
        for(const auto&n:nums){
            insert(n);
        }
        int ans=0;
        for(const auto&n:nums){
            ans=max(ans, findMax(n));
        }
        return ans;
    }
};

/*
XOR:位元相同為 0 ， 位元不同為 1
一樣運用到 Trie 樹的概念
用 children[0] 跟 children [1] 來儲存各個數字的 bit位元
要找到兩數 XOR 之後最大的數，就要盡量找到不一樣的 bit，並且越高位元影響越大
透過 insert 函數，將陣列中所有的數加入 Trie 樹中
接著透過 find Max 的函數開始找兩數 XOR 之後最大的數
先求最大位元的 bit 數以及相反的 bit 數，如果有相反的bit數，就將其加總起來，並且繼續往下
若是沒有也一樣繼續往下找，最後比較大小之後回傳ans
*/
