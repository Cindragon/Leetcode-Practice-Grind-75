class Solution {
public:
    long long flowerGame(int n, int m) {
        long long oddn=(1+n)/2;
        long long evenn=n/2;
        long long oddm=(1+m)/2;
        long long evenm=m/2;
        return oddn*evenm+evenn*oddm;
        // return (long long)m*n/2
    }
};

/*
在花的總數是奇數的時候，先手的 Alice 一定會贏
所以要算所有和為奇數的組合數
1 到 \U0001d45b 的數字中，奇數有 (n+1)/2 個，偶數有 n/2 個
因此只要將組合的個數相乘即可
也可以簡化成 return (long long)m*n/2，因為答案一定是 總數的一半
*/
