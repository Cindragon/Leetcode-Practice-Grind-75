class Solution {
public:
    int finalValueAfterOperations(vector<string>& operations) {
        int add=0, dele=0;
        for(const auto&o:operations){
            if(o=="X++"||o=="++X")  add++;
            else dele--;
        }
        return add+dele;
    }
};
