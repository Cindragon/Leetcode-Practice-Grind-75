class Robot {
private:
    int x=0, y=0, width=0, height=0;
    vector<vector<int>> dirs{
        {1,0}, {0, 1}, {-1, 0}, {0, -1}
    };
    int dir=0;
public:
    Robot(int width, int height) {
        this->width=width;
        this->height=height;
    }
    
    void step(int num) {
        int perimeter=2*(width+height-2); //機器人走一圈要多少步
        num%=perimeter;
        if(num==0 &&(x==0 && y==0)){
            dir=3;
            return;
        }
        while(num--){
            int nx=x+dirs[dir][0];
            int ny=y+dirs[dir][1];
            if(nx<0 || nx>=width || ny<0 || ny>=height){
                dir=(dir+1)%4;
                nx=x+dirs[dir][0];
                ny=y+dirs[dir][1];
            }
            x=nx;
            y=ny;
        }
    }
    
    vector<int> getPos() {
        return {x, y};
    }
    
    string getDir() {
        vector<string> d{"East", "North", "West", "South"};
        return d[dir];
    }
};

/**
 * Your Robot object will be instantiated and called as such:
 * Robot* obj = new Robot(width, height);
 * obj->step(num);
 * vector<int> param_2 = obj->getPos();
 * string param_3 = obj->getDir();
 */
 
 /*
 這題的觀念是機器人會不斷繞圈
 要找到機器人的位置以及其面對的方向
 因此透過計算 perimeter 的步數
 先找到機器人在走完步數後的相對位置
 並且透過 dir 這個變數來找到機器人會面向哪邊
 */
