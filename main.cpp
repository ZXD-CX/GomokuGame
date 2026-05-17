#include"Gomoku.h"
#include <graphics.h>
int main() {
	InitGraph();//初始化图形界面
	DrawLine();//绘制棋盘
	DrawPoint();// 绘制星位点
	GameStart();//启动游戏
	closegraph();//关闭图形界面
	return 0;
}

