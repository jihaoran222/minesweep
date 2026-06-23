#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<graphics.h>
#include<mmsystem.h>
#pragma comment(lib,"winmm.lib") 
#define ROW 10
#define COL 10
void show(int map[][COL]);
void init(int map[][COL]);
void draw(int map[][COL]);
void mousemsg(ExMessage* msg, int map[][COL]);
void boom(int map[][COL], int row, int col);
int judge(int map[][COL], int row, int col);


IMAGE imgs[12];
void loadimg() {
	loadimage(&imgs[0], "0.png");
	loadimage(&imgs[1], "1.png");
	loadimage(&imgs[2], "2.png");
	loadimage(&imgs[3], "3.png");
	loadimage(&imgs[4], "4.png");
	loadimage(&imgs[9], "9.png");
	loadimage(&imgs[10], "10.png");
	loadimage(&imgs[11], "11.png");
}


int main()
{
	initgraph(500, 500);
	int map[10][10] = { 0 };//扫雷地图
	init(map);
	HWND hwnd = GetHWnd();
	

	//游戏主循环
	while (1) {
		ExMessage msg;
		while (peekmessage(&msg, EM_MOUSE)) {
			switch (msg.message) {
			case WM_LBUTTONDOWN:
			case WM_RBUTTONDOWN:
				mousemsg(&msg, map);
				int result = judge(map, msg.y / 50, msg.x / 50);
				if (result == -1) {
					draw(map);
					mciSendString(_T("play bang.mp3"), 0, 0, 0);
					MessageBox(hwnd, _T("你被W炸啦!"), _T("BOOM"), MB_OK);
					return 0;
				}
				if (result == 1) {
					draw(map);
					MessageBox(hwnd, _T("清雷成功~!"), _T("bang~"), MB_OK);
					return 0;
				}
				break;
			}
		}
		draw(map);
	}
	//show(map);
	
	getchar();
}


void show(int map[][COL])
{
	for (int i = 0; i < ROW; i++) {
		for (int k = 0; k < COL; k++) {
			printf("%2d ", map[i][k]);
		}
		printf("\n");
	}
}


//初始化
void init(int map[][COL])
{
	mciSendString(_T("play C418.mp3"), 0, 0, 0);
	mciSendString(_T("play C418.mp3 repeat"), 0, 0, 0);
	loadimg();
	srand(time(NULL));
	//随机放置十个雷
	for (int i = 0; i < 10; i++) {
		int r = rand() % ROW;
		int c = rand() % COL;
		if (map[r][c] == 0) {
			map[r][c] = -1;
		} else {
			i--;
		}
	}

	for (int i = 0; i < ROW; i++) {
		for (int k = 0; k < COL; k++) {
			if (map[i][k] == -1) {
				for (int r = i - 1; r <= i + 1; r++) {
					for (int c = k - 1; c <= k + 1; c++) {
						if ((r >= 0 && r < ROW && c >= 0 && c < COL) && map[r][c] != -1) map[r][c]++;
					}
				}
			}
		}
	}

	//加密
	for (int i = 0; i < ROW; i++) {
		for (int k = 0; k < COL; k++) {
			map[i][k] += 20;
			}
		}

}


//绘制
void draw(int map[][COL]) {
	for (int i = 0; i < ROW; i++) {
		for (int k = 0; k < COL; k++) {
			if (map[i][k] >= 0 && map[i][k] <= 8) {
				putimage(k * 50, i * 50, &imgs[map[i][k]]);
			}
			else if (map[i][k] == -1) {
				putimage(k * 50, i * 50, &imgs[9]);
			}
			else if (map[i][k] >= 19 && map[i][k] <= 28) {
				putimage(k * 50, i * 50, &imgs[10]);
			}
			else if (map[i][k] >= 39) {
				putimage(k * 50, i * 50, &imgs[11]);
			}
		}
	}
}

//鼠标
void mousemsg(ExMessage* msg, int map[][COL]) {
	//左键打开，右键标记
	int r = msg->y / 50;
	int c = msg->x / 50;
	if (msg->message == WM_LBUTTONDOWN) {
		mciSendString(_T("play click.mp3"), 0, 0, 0);
		if (map[r][c] >= 19 && map[r][c] <= 28) {
			map[r][c] -= 20;
			boom(map, r, c);
		}
	} else {
		if (map[r][c] >= 19 && map[r][c] <= 28) {
			map[r][c] += 20;
		}
		else if (map[r][c] >= 39) {
			map[r][c] -= 20;
			}
	}
}

//连续炸格子
void boom(int map[][COL], int row, int col) {
	if (map[row][col] == 0) {
		for (int r = row - 1; r <= row + 1; r++) {
			for (int c = col - 1; c <= col + 1; c++) {
				if (r >= 0 && r < ROW && c >= 0 && c <= COL && map[r][c] > 19 && map[r][c] <= 28) {
					map[r][c] -= 20;
					boom(map, r, c);
				}
			}
		}
	}
}

//判断
int judge(int map[][COL], int row, int col) {
	if (map[row][col] == 19 || map[row][col] == -1) {
		return -1;
	}
	int cnt = 0;
	for (int i = 0; i < ROW; i++) {
		for (int k = 0; k < COL; k++) {
			if (map[i][k] >= 0 && map[i][k] <= 8) cnt++;
		}
	}
	if (cnt == 90) return 1;
	return 0;
}