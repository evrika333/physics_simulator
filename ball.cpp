#include <iostream>
using namespace std;
	int abs(int num){
		if(num <0)
			return -1*num;
		return num;
	}


int main(){

	int center_x=5;
	int center_y=5;

	int canva[20][20]={};

	int radius=3;
	for(int y=center_y-radius;y<=center_y+radius;y++){
		for(int x=center_x-radius;x<=center_x+radius;x++){
			if(abs((x-center_x)*(x-center_x))+abs((y-center_y)*(y-center_y))<=(radius*radius))
				canva[x][y]=1;
		}
	}
	canva[center_x][center_y]= 2;
	for(int i=0;i<20;i++){
		for(int j=0;j<20;j++)
			cout<<canva[i][j];
		cout<<endl;
	}


return 0;
}
