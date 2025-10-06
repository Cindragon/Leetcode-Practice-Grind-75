class TrieNode{
public:
    TrieNode* children[26];
    bool isEnd;
    TrieNode():isEnd(false){
        for(int i=0;i<26;++i){
            children[i]=nullptr;
        }
    }
};

class Trie {
private:
    TrieNode* root;
public:
    Trie() {
        root=new TrieNode();
    }
    
    void insert(string word) {
        TrieNode* node=root;
        for(const auto&c:word){
            int index=c-'a';
            if(!node->children[index]){
                node->children[index]=new TrieNode();
            }
            node=node->children[index];
        }
        node->isEnd=true;
    }
    
    bool search(string word) {
        TrieNode* node=root;
        for(const auto&c:word){
            int index=c-'a';
            if(!node->children[index])  return false;
            node=node->children[index];
        }
        return node->isEnd;
    }
    
    bool startsWith(string prefix) {
        TrieNode* node=root;
        for(const auto&c:prefix){
            int index=c-'a';
            if(!node->children[index])  return false;
            node=node->children[index];
        }
        return true;
    }
};

/**
 * Your Trie object will be instantiated and called as such:
 * Trie* obj = new Trie();
 * obj->insert(word);
 * bool param_2 = obj->search(word);
 * bool param_3 = obj->startsWith(prefix);
 */

 /*
 先建立整個 Trie 字典樹的規則：26個字母的開頭，以及bool isEnd 進行判斷是否到單字的盡頭
 Trie()：建構式，將 root 初始化為新的 Trie 樹
 insert：把字加進去，如果沒有這個字母就創新的點
 search：找這個字，如果沒有這個字 return false，最後回傳是否到盡頭(isEnd)
 startWith：跟 search 很像，但是如果遇到沒有的字母直接回傳 false，不然就return true
 */
