#define _CRT_SECURE_NO_WARNINGS
#include <graphics.h>
#include<stdio.h>
#include"Gomoku.h"
#define LIN_NUM 15 //X  棋盘：15×15
#define CLO_NUM 15 //Y
#define CHESS_RADIUS 16 //棋子半径(命中半径)
bool isblack = true; //判断当前是否该下黑棋/白棋
int Board[LIN_NUM][CLO_NUM] = { 0 }; //数组，不重复落子 黑棋为1 白棋为2，
bool ShowWinUI = false;  // 是否正在显示胜利界面
IMAGE img; //定义背景
//初始化图形界面
void InitGraph() 
{
	initgraph(600, 600); //初始化绘图窗口
	loadimage(NULL, _T("111.png")); //加载
	DrawLine();
	DrawPoint();
	//“截图”初始图像->干净棋盘(没有棋子)
	getimage(&img, 0, 0, 600, 600);
}
//绘制棋盘
void DrawLine()
{
	setlinecolor(BLACK);
	for (int i = 0; i < LIN_NUM; ++i) {
		line(20, i * 40 + 20, 580, i * 40 + 20);
	}
	for (int i = 0; i < CLO_NUM; ++i) {
		line(i * 40 + 20, 20, i * 40 + 20, 580);
	}
}
//绘制星位点
void DrawPoint() 
{
	setfillcolor(BLACK);
	fillcircle(140, 140, 5);
	fillcircle(460, 140, 5);
	fillcircle(300, 300, 5);
	fillcircle(140, 460, 5);
	fillcircle(460, 460, 5);
}
//绘制棋子，且每次落子不同颜色
void Drawchess(int x, int y) 
{
	if (isblack) {
		setfillcolor(BLACK);
		setcolor(BLACK);
	}
	else {
		setfillcolor(WHITE);
		setcolor(BLACK);
	}
	fillcircle(x, y, CHESS_RADIUS);
	isblack = !isblack;
}
//从(x,y)开始找5连
bool CheckDirectiion(int x, int y, int dx, int dy) 
{
	int color = Board[x][y];
	int count = 1;
	//正方向
	int i = x + dx, j = y + dy;
	while (i >= 0 && i < LIN_NUM && j >= 0 && j < CLO_NUM && Board[i][j] == color) {
		count++;
		i += dx;
		j += dy;
	}
	//反方向
	i = x - dx, j = y - dy;
	while (i >= 0 && i < LIN_NUM && j >= 0 && j < CLO_NUM && Board[i][j] == color) {
		count++;
		i -= dx;
		j -= dy;
	}
	return count >= 5;
} 
//判断各个方向五连
bool GameWin(int x, int y) 
{
	return CheckDirectiion(x, y, 1, 0)|| //横
	       CheckDirectiion(x, y, 0, 1)|| //竖
	       CheckDirectiion(x, y, 1, 1)|| //主对角线
	       CheckDirectiion(x, y, 1, -1); //副对角线
}
//启动游戏
void GameStart() 
{
	ExMessage msg;
	int lastX = -1, lastY = -1;
	while (1) {
		msg = getmessage(); //获取消息
		// 重新开始或退出
		if (ShowWinUI && msg.message == WM_LBUTTONDOWN) {

			// 左半边：重新开始
			if (msg.x < 300) {
				RestartGame(); //重新
				ShowWinUI = false;
				continue;
			}
			// 右半边：退出
			else {
				closegraph();//关闭界面
				exit(0); //退出程序
			}
			continue;
		}
		if (!ShowWinUI && msg.message == WM_MOUSEMOVE) {
			//鼠标像素->最近像素交叉点
			int X = (msg.x - 20 + 20) / 40 * 40 + 20; 
			int Y = (msg.y - 20 + 20) / 40 * 40 + 20;
			//棋盘坐标
			int XX = (X - 20) / 40; 
			int YY = (Y - 20) / 40;
			//越界不下棋子
			if (XX < 0 || XX >= LIN_NUM || YY < 0 || YY >= CLO_NUM)
				continue;
			// 防重复
			if (XX == lastX && YY == lastY)
				continue;
			// 擦除
			RedrawAll();
			if (Board[XX][YY] == 0) {
				DrawPreviewChess(X, Y);
			}
			lastX = XX;
			lastY = YY;
		}

		// 鼠标点击消息
		if (!ShowWinUI && msg.message == WM_LBUTTONDOWN) {

			int X = (msg.x - 20 + 20) / 40 * 40 + 20;
			int Y = (msg.y - 20 + 20) / 40 * 40 + 20;
			int XX = (X - 20) / 40;
			int YY = (Y - 20) / 40;

			if (XX < 0 || XX >= LIN_NUM || YY < 0 || YY >= CLO_NUM)
				continue; 
			int dx = msg.x - X;
			int dy = msg.y - Y;
			//命中判定 半径16
			if (dx * dx + dy * dy > CHESS_RADIUS * CHESS_RADIUS)
				continue; 
			//防止重复落子
			if (Board[XX][YY] != 0) 
				continue;
			//下棋并换下一次落子颜色
			Drawchess(X, Y);
			Board[XX][YY] = isblack ? 2 : 1;
			if (GameWin(XX, YY)) {
				DrawWinUI(isblack ? _T("白棋胜利") : _T("黑棋胜利"));
				ShowWinUI = true;
			}
		}
	}
}
//预览棋子
void DrawPreviewChess(int x, int y)
{
	if (isblack) {
		setfillcolor(DARKGRAY); //深灰色填充
		setcolor(BLACK); //黑色边框
		fillcircle(x, y, CHESS_RADIUS);
	}
	else {
		setfillcolor(LIGHTGRAY); // 浅灰色填充
		setcolor(WHITE); // 白色边框
		fillcircle(x, y, CHESS_RADIUS);
	}
}
//胜利界面
void DrawWinUI(const TCHAR* text) //TCHAR:字符类型宏
{
	cleardevice(); //清屏

	settextcolor(WHITE); //字体颜色
	settextstyle(40, 0, _T("微软雅黑"));//字体样式
	outtextxy(200, 180, text); //指定位置输出字符串

	settextstyle(25, 0, _T("微软雅黑"));
	outtextxy(120, 260, _T("点击左侧：重新开始"));
	outtextxy(320, 260, _T("点击右侧：退出"));
}
//清屏，重新画
void RedrawAll() 
{
	cleardevice();// 清除屏幕内容
	putimage(0, 0, &img); //将“截图”内容搬过来 恢复干净棋盘
	DrawLine();
	DrawPoint();
	//恢复已下棋子
	for (int i = 0; i < LIN_NUM; i++) {
		for (int j = 0; j < CLO_NUM; j++) {
			if (Board[i][j] == 1) {
				setfillcolor(BLACK);
				fillcircle(20 + i * 40, 20 + j * 40, CHESS_RADIUS);
			}
			else if (Board[i][j] == 2) {
				setfillcolor(WHITE);
				setcolor(BLACK);
				fillcircle(20 + i * 40, 20 + j * 40, CHESS_RADIUS);
			}
		}
	}
}
//重新开始
void RestartGame() 
{
	// 清空棋盘
	for (int i = 0; i < LIN_NUM; i++) {
		for (int j = 0; j < CLO_NUM; j++) {
			Board[i][j] = 0;
		}
	}
	// 继续黑棋先手
	isblack = true;
	// 重画界面
	RedrawAll();
}

