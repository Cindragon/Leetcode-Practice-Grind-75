class Solution {
private:
    struct TrieNode{
        TrieNode* children[26]; //全部26個字母
        string word;
        TrieNode():word(""){ //建構式初始化各節點
            for(int i=0;i<26;++i){
                children[i]=nullptr;
            }
        }
    };

    //建構 Trie 樹
    TrieNode* buildTrie(vector<string>& words){
        TrieNode* root=new TrieNode();
        for(const auto&w:words){
            TrieNode* node=root;
            for(const auto&c:w){
                int index=c-'a';
                if(!node->children[index]){
                    node->children[index]=new TrieNode();
                }
                node=node->children[index];
            }
            node->word=w;
        }
        return root;
    }

    int m, n;
    vector<int> dir={1, 0, -1, 0, 1};

    void dfs(vector<vector<char>>& board, int i, int j, TrieNode* node, vector<string>& res){
        char c=board[i][j];
        if(c=='#'||!node->children[c-'a']) return;  //找過了或是Trie沒有這個開頭的字
        node=node->children[c-'a'];
        if(node->word!=""){
            res.push_back(node->word);
            node->word="";
        }
        board[i][j]='#';
        for(int k=0;k<4;++k){
            int nx=i+dir[k];
            int ny=j+dir[k+1];
            if(nx>=0 && nx<m && ny>=0 && ny<n){
                dfs(board, nx, ny, node, res);
            }
        }
        board[i][j]=c;
    }
public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        vector<string> res;
        m=board.size();
        n=board[0].size();
        TrieNode* root=buildTrie(words);
        
        for(int i=0;i<m;++i){
            for(int j=0;j<n;++j){
                dfs(board, i, j, root, res);
            }
        }
        return res;
    }
};

/*
透過建立 Trie 字典樹來進行剪枝並且減少運算時間

Trie 字典樹：
    建立 26 個字母的頭節點，並且在節點的最後儲存這個單字，並且儲存 words 陣列裡的所有單字

DFS+回溯算法：
    一樣用 DFS 的方式遍歷整個 borad ，在遍歷時透過回溯的方式取代還原原本的字符
    其中有幾個邊界條件：找過這個字母或是原本 Trie 就沒有的字，直接回傳
    如果回溯到最後的 word 為非空字串，直接加入 res
    一開始先取代原本的字母(避免重複)，從 4 個方向來進行回溯，在邊界中繼續 DFS，最後再把字母取代回去
在主函式中，從 board[0][0] 開始遍歷，最後回傳已經加完單字的 res
*/
