class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n=hamsters.size();
        int count=0;
        for(int i=0;i<n;i++){
            if(hamsters[i]=='.'||hamsters[i]=='B'){ // 忽略空格或是 Buckets
                continue;
            }
            if(i-1>=0 && hamsters[i-1]=='B'){ //左邊如果已經有 Buckets 也忽略
                continue;
            }
            if(i+1<n && hamsters[i+1]=='.'){ //右邊是空的，並且沒有超出範圍，放一個 Bucket
                hamsters[i+1]='B';
                count++; //計算 Buckets
            }
            else{
                if(i-1>=0 && hamsters[i-1]=='.'){ //如果左邊是空的，再放 Buckets
                    count++;
                }
                else
                    return -1; //代表空間不夠放
            }
        }
        return count;
    }
};

/*
在放 Buckets 的時候要注意，如果左右兩邊都可以放，要優先放在 H 右邊，因為可以順便餵飽下一隻相隔的倉鼠。
*/