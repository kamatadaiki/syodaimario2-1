#include "project.h"
Timer::Timer()
{
}

void Timer::OnCreate()
{
	x = 180.0f;
	y = 4.0f;
	Graph = LoadGraph("Assets/Texturemario.png");
}

void Timer::OnUpdate()
{
	if (time >= 100.0f)
	{
		hundred = (time / 100);
		ten = (time - (hundred * 100)) / 10;
		one = (time - (hundred * 100) - (ten * 10));
	}
	if (time >= 10.0f && time < 100.0f)
	{
		hundred = 0;
		ten = (time / 10);
		one = (time - (ten * 10));
	}
	if (time < 10.0f)
	{
		hundred = 0;
		ten = 0;
		one = time;
	}
}

void Timer::OnDraw()
{
	Width = 28.0f;
	Height = 8.0f;
	ScrX = 201.0f;
	ScrY = 0.0f;

	DrawRectGraph(x, y, ScrX, ScrY, Width, Height, Graph, TRUE, 0, 0);
	DrawRectGraph(x + 4.0f + Width, y, ScrX + hundred * 4, 8, 4.0f, 8.0f, Graph, TRUE, 0, 0);
	DrawRectGraph(x + 10.0f + Width, y, ScrX + ten * 4, 8, 4.0f, 8.0f, Graph, TRUE, 0, 0);
	DrawRectGraph(x + 16.0f + Width, y, ScrX + one * 4, 8, 4.0f, 8.0f, Graph, TRUE, 0, 0);
}

void Timer::GetTimer(const int Timer)
{
	time = Timer;
}
