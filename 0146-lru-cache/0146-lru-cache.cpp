class LRUCache {
private:
    struct Node{
        int key;
        int value;
        Node* prev;
        Node* next;
        Node(int k, int v):key(k), value(v), prev(nullptr), next(nullptr){}
    };

    int capacity;
    unordered_map<int, Node*> cache;
    Node* dummyHead; //head 跟 tail 都有點想是 dummyhead 的作用
    Node* dummyTail;

    void remove(Node* node){
        node->prev->next=node->next;
        node->next->prev=node->prev;
    }

    void insert(Node* node){//-> 將節點插入到 head 後面，表示最近使用
        node->next=dummyHead->next;
        node->prev=dummyHead;
        dummyHead->next->prev=node;
        dummyHead->next=node;
    }
public:
    LRUCache(int capacity) {
        this->capacity=capacity;    //當前物件的指標
        dummyHead=new Node(0, 0);
        dummyTail=new Node(0, 0);
        dummyHead->next=dummyTail;
        dummyTail->prev=dummyHead;
    }
    
    int get(int key) {
        if(cache.find(key)==cache.end()) return -1;
        Node* node=cache[key];
        remove(node);
        insert(node);
        return node->value;
    }
    
    void put(int key, int value) {
        if(cache.find(key)!=cache.end()){
            Node* node=cache[key];
            node->value=value;
            remove(node);
            insert(node);
        }
        else{
            if(cache.size()==capacity){
                Node* leastUsed = dummyTail->prev;
                remove(leastUsed);
                cache.erase(leastUsed->key);
                delete leastUsed;
            }
            Node* newNode= new Node(key, value);
            cache[key]=newNode;
            insert(newNode);
        }
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */

 /*
使用雙向鏈結串列 跟 map 來儲存 key 跟 value
建立一個 struct node，其中包含了 key value prev 跟 next(方便在查找刪除時可以在 O(1) 完成)
Node dummyHead 跟 dummyTail 是類似於 dummyhead 的作用，dummyHead->next 存放最近用過的元素，dummyHTail->prev 存放最不常被用的元素
remove 則是將當前節點與前後節點的連結斷開，insert 則是將當前元素成為 dummyHead->next

在建構式時將 capacity 設定好，並且初始化 dummyHead 跟 dummyTail，將其建立連結
get:
   - 如果 key 不存在 → return -1  
   - 如果存在：
       1. 移除該節點 (remove)  
       2. 插入到 dummyHead 後 (insert)  
       3. 返回 value
put:
   - 如果 key 已存在：
       1. 更新 value  
       2. 移動節點到 dummyHead 後 (最近使用)
   - 如果 key 不存在：
       1. 若容量已滿 → 刪除 dummyTail->prev 節點（最久未使用）並從 map 移除  
       2. 新增節點，插入 dummyHead 後，並加入 map
 */
