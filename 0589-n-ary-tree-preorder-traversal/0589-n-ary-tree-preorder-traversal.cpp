/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> children;

    Node() {}

    Node(int _val) {
        val = _val;
    }

    Node(int _val, vector<Node*> _children) {
        val = _val;
        children = _children;
    }
};
*/

class Solution {
public:
    void travel(Node* root, vector<int> &ans){
        ans.push_back(root->val);
        for(int i=0;i<root->children.size();i++)//for(auto i:root->children)
        {
            travel(root->children[i],ans);
        }
    }
public:
    vector<int> preorder(Node* root) {
        vector<int> ans;
        if(root==NULL){
            return ans;
        }
        travel(root, ans);
        return ans;
    }
};
