#pragma once
#include "project.h"

class Timer
{
	int Graph;
	float Width;
	float Height;
	float ScrX;
	float ScrY;
public:
	float x;
	float y;
	int time;
	int hundred;
	int ten;
	int one;
	Timer();
	~Timer() {};
	void OnCreate();
	void OnUpdate();
	void OnDraw();
	void GetTimer(const int Timer);
};