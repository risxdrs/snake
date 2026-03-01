#include <unordered_map>
#include <cmath>
#include <iostream>
#include <deque>
#include <termios.h>
#include <unistd.h>
using namespace std;
#define h 30
#define w 146
bool play=true;
struct point{
	int x,y;
	bool operator==(const point& o) const {
		return x == o.x && y == o.y;
	}
};
struct pointHash{
	size_t operator()(const point& p) const {
		return hash<int>()(p.x) ^ (hash<int>()(p.y) << 16);
	}
};
class board{
	public:
		char board[h][w];
		int dir = 3;
		int ax=-1,ay=-1,size=1;
		deque<point> snake;
		void init(){
			for(int i=0;i<h;i++){
				for(int j=0;j<w;j++){
					board[i][j]='.';
				}
			}
		}
		void snakeinit(){
			snake.push_front({h/2,10});
		}
		void printsnake(){
			for(auto i : snake){
				board[i.y][i.x]='#';
			}
		}
		void moveSnake(){
			point head = snake.front();
			switch(dir){
				case 0: head.y--; break; 
				case 1: head.y++; break; 
				case 2: head.x--; break; 
				case 3: head.x++; break; 
			}
			if(head.y<0 || head.y>=h || head.x < 0 || head.x >=w){
				play = false;
			}
			snake.push_front(head);
			if(head.x == ax && head.y == ay){
				ax = -1;
				ay = -1;
				size++;
			} else {
				point prev=snake.back();
				board[prev.y][prev.x]='.';
				snake.pop_back();
			}
		}
		void ver(){
			unordered_map <point,int,pointHash> a;
			for(auto i : snake){
				if(a.find(i) == a.end()){
					a.insert({i,1});
				}
				else{
					play=false;
				}
			}	
		}
		void print(){
			system("clear");
			for(int i=0;i<h;i++){
				for(int j=0;j<w;j++){
					cout<<board[i][j];
				}
				cout<<'\n';
			}
		}
		// dir: 0=up, 1=down, 2=left, 3=right
	void readDir(){
		struct termios oldt, newt;
		tcgetattr(STDIN_FILENO, &oldt);
		newt = oldt;
		newt.c_lflag &= ~(ICANON | ECHO);
		newt.c_cc[VMIN] = 0;
		newt.c_cc[VTIME] = 0;
		tcsetattr(STDIN_FILENO, TCSANOW, &newt);

		char c;
		if (read(STDIN_FILENO, &c, 1) == 1 && c == '\033') {
			if (read(STDIN_FILENO, &c, 1) == 1 && c == '[') {
				if (read(STDIN_FILENO, &c, 1) == 1) {
					switch (c) {
						case 'A': dir = 0; break;
						case 'B': dir = 1; break;
						case 'C': dir = 3; break;
						case 'D': dir = 2; break;
					}
				}
			}
		}

		tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
	}
	void spawnapple(){
			if(ax==-1 && ay==-1){	
				int x=rand()%w,y=rand()%h;
				ax=x;ay=y;
				board[y][x]='0';
			}
		}
}; 
int main(){
	board b;
	b.init();
	b.snakeinit();
	while(play){
		b.print();
		b.spawnapple();
		b.readDir();
		b.moveSnake();
		b.printsnake();
		b.ver();
		usleep(100000); // 100ms per frame
	}

}
