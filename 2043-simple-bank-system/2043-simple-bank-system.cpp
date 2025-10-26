class Bank {
private:
    vector<long long> a;
public:
    Bank(vector<long long>& balance) {
        a.resize(balance.size()+1);
        for(int i=1;i<=balance.size();++i){
            a[i]=balance[i-1];
        }
    }
    
    bool transfer(int account1, int account2, long long money) {
        if(account1>=a.size() || account2>=a.size()||account1<=0 || account2<=0)    return false;
        if(a[account1]>=money){
            a[account1]-=money;
            a[account2]+=money;
            return true;
        }
        else    return false;
    }
    
    bool deposit(int account, long long money) {
        if(account>=a.size() || account<=0)    return false;
        a[account]+=money;
        return true;
    }
    
    bool withdraw(int account, long long money) {
        if(account>=a.size() || account<=0)    return false;
        if(a[account]>=money){
            a[account]-=money;
            return true;
        }
        else return false;
    }
};

/**
 * Your Bank object will be instantiated and called as such:
 * Bank* obj = new Bank(balance);
 * bool param_1 = obj->transfer(account1,account2,money);
 * bool param_2 = obj->deposit(account,money);
 * bool param_3 = obj->withdraw(account,money);
 */
