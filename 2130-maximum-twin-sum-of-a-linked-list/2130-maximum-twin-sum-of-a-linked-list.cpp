/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    int pairSum(ListNode* head) {
        stack<int> st1;
        int size=0;
        ListNode *ptr=head;
        while(ptr!=NULL){
            size++;
            ptr=ptr->next;
        }
        for(int i=0;i<size/2;i++){
            st1.push(head->val);
            head=head->next;
        }
        int ans=0, sum=0;
        while(head!=NULL){
            sum=st1.top()+head->val;
            st1.pop();
            ans=max(sum, ans);
            head=head->next;
        }
        return ans;
    }
};
