#pragma once
#include <tchar.h>
//函数声明
void InitGraph(); //初始化图形界面，加载背景
void DrawLine();  //绘制棋盘网格线
void DrawPoint(); //绘制星位点
void Drawchess(int x, int y); //指定像素绘制棋子
bool CheckDirectiion(int x, int y, int dx, int dy); //从(x,y)开始，判断某一方向是否五连
bool GameWin(int x, int y); //判断四个方向是否胜利
void GameStart(); //主循环，处理鼠标点击落子逻辑
void DrawPreviewChess(int x, int y); //预览棋子
void DrawWinUI(const TCHAR* text); //胜利页面
void RedrawAll(); //清屏重新画已下棋子
void RestartGame(); //重新开始

