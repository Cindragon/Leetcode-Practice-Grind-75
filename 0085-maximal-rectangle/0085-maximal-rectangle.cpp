class Solution {
public:
    int maximalRectangle(vector<vector<char>>& matrix) {
        int m=matrix.size();
        int n=matrix[0].size();
        int ans=0;
        vector<int> heights(n+1, 0);
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                if(matrix[i][j]=='1'){
                    heights[j]+=1;
                }
                else
                    heights[j]=0;
            }
            stack<int> st;
            st.push(-1);
            for(int j=0;j<n+1;j++){
                while(st.top()!=-1 && heights[j]< heights[st.top()]){
                    int h=heights[st.top()];
                    st.pop();
                    int w=j-st.top()-1;
                    ans=max(ans, w*h);
                }
                st.push(j);
            }
        }
        return ans;
    }
};
