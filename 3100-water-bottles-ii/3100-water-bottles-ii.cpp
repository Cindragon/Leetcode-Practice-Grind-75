class Solution {
public:
    int maxBottlesDrunk(int numBottles, int numExchange) {
        int ans=numBottles;
        int empty=numBottles;
        while(empty>=numExchange){
            empty-=numExchange;
            ans++;
            numExchange++;
            empty++;
        }
        return ans;
    }
};
