/****************************************************************************************** 
 *	Chili DirectX Framework Version 16.07.20											  *	
 *	Game.cpp																			  *
 *	Copyright 2016 PlanetChili.net <http://www.planetchili.net>							  *
 *																						  *
 *	This file is part of The Chili DirectX Framework.									  *
 *																						  *
 *	The Chili DirectX Framework is free software: you can redistribute it and/or modify	  *
 *	it under the terms of the GNU General Public License as published by				  *
 *	the Free Software Foundation, either version 3 of the License, or					  *
 *	(at your option) any later version.													  *
 *																						  *
 *	The Chili DirectX Framework is distributed in the hope that it will be useful,		  *
 *	but WITHOUT ANY WARRANTY; without even the implied warranty of						  *
 *	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the						  *
 *	GNU General Public License for more details.										  *
 *																						  *
 *	You should have received a copy of the GNU General Public License					  *
 *	along with The Chili DirectX Framework.  If not, see <http://www.gnu.org/licenses/>.  *
 ******************************************************************************************/
 /******************************************************************************************
 *	Chili DirectX Framework Version 16.07.20											  *
 *	Game.cpp																			  *
 ******************************************************************************************/
#include "MainWindow.h"
#include "Game.h"
#include <algorithm>
#include <cmath>

template<typename T>
T clamp(T val, T lo, T hi) {
	if (val < lo) return lo;
	if (val > hi) return hi;
	return val;
}

Game::Game(MainWindow& wnd)
	:
	wnd(wnd),
	gfx(wnd)
{
}

void Game::Go()
{
	gfx.BeginFrame();
	UpdateModel();
	ComposeFrame();
	gfx.EndFrame();
}

void Game::UpdateModel()
{
	if (wnd.kbd.KeyIsPressed(VK_SPACE) && !snowballLaunched)
	{
		if (!spacePressed) {
			float computedSpeed = 0.0f;
			if (ComputeRequiredSpeedForTarget(computedSpeed))
			{
				LaunchSnowball(computedSpeed);
			}
			else
			{
				invalidTargetTimer = 30;
			}
			spacePressed = true;
		}
	}
	else {
		spacePressed = false;
	}

	if (snowballLaunched)
	{
		HandleSnowballPos();
	}
	else {
		HandlePlayerPos();
	}

	if (invalidTargetTimer > 0) invalidTargetTimer--;
}

void Game::HandleSnowballPos()
{
	const float dt = 0.03f;

	x += vx * dt;
	y += vy * dt;
	vy += g * dt;

	if (x <= 0.0f || x >= static_cast<float>(gfx.ScreenWidth) - (float)snowballSize - 1.0f ||
		y <= snowballSize || y >= static_cast<float>(gfx.ScreenHeight) - (float)snowballSize - 1.0f)
	{
		snowballLaunched = false;
		x = 10.0f;
		y = 300.0f;
		vx = 0.0f;
		vy = 0.0f;
	}
}

void Game::DrawPlayer(int x, int y)
{
	gfx.PutPixel(x, y - 4, 255, 255, 255);
	gfx.PutPixel(x, y - 3, 255, 255, 255);
	gfx.PutPixel(x, y - 2, 255, 255, 255);
	gfx.PutPixel(x - 4, y, 255, 255, 255);
	gfx.PutPixel(x - 3, y, 255, 255, 255);
	gfx.PutPixel(x - 2, y, 255, 255, 255);
	gfx.PutPixel(x + 2, y, 255, 255, 255);
	gfx.PutPixel(x + 3, y, 255, 255, 255);
	gfx.PutPixel(x + 4, y, 255, 255, 255);
	gfx.PutPixel(x, y + 2, 255, 255, 255);
	gfx.PutPixel(x, y + 3, 255, 255, 255);
	gfx.PutPixel(x, y + 4, 255, 255, 255);
}

void Game::DrawPlayerSelect(int x, int y)
{
	gfx.PutPixel(x - 4, y - 4, 255, 255, 255);
	gfx.PutPixel(x - 3, y - 4, 255, 255, 255);
	gfx.PutPixel(x - 2, y - 4, 255, 255, 255);
	gfx.PutPixel(x + 2, y - 4, 255, 255, 255);
	gfx.PutPixel(x + 3, y - 4, 255, 255, 255);
	gfx.PutPixel(x + 4, y - 4, 255, 255, 255);
	gfx.PutPixel(x - 4, y - 3, 255, 255, 255);
	gfx.PutPixel(x + 4, y - 3, 255, 255, 255);
	gfx.PutPixel(x - 4, y - 2, 255, 255, 255);
	gfx.PutPixel(x + 4, y - 2, 255, 255, 255);
	gfx.PutPixel(x - 4, y + 2, 255, 255, 255);
	gfx.PutPixel(x + 4, y + 2, 255, 255, 255);
	gfx.PutPixel(x - 4, y + 3, 255, 255, 255);
	gfx.PutPixel(x + 4, y + 3, 255, 255, 255);
	gfx.PutPixel(x - 4, y + 4, 255, 255, 255);
	gfx.PutPixel(x - 3, y + 4, 255, 255, 255);
	gfx.PutPixel(x - 2, y + 4, 255, 255, 255);
	gfx.PutPixel(x + 2, y + 4, 255, 255, 255);
	gfx.PutPixel(x + 3, y + 4, 255, 255, 255);
	gfx.PutPixel(x + 4, y + 4, 255, 255, 255);
}
  
void Game::HandlePlayerPos()
{
	const float minX = x + static_cast<float>(std::max(pSize, snowballSize));
	const float maxX = static_cast<float>(gfx.ScreenWidth - std::max(pSize, snowballSize) - 1);
	const float minY = snowballSize + static_cast<float>(std::max(pSize, snowballSize));
	const float maxY = static_cast<float>(gfx.ScreenHeight - std::max(pSize, snowballSize) - 1);

	if (wnd.kbd.KeyIsPressed(VK_RIGHT)) px += 3;
	if (wnd.kbd.KeyIsPressed(VK_LEFT))  px -= 3;
	if (wnd.kbd.KeyIsPressed(VK_UP))    py -= 3;
	if (wnd.kbd.KeyIsPressed(VK_DOWN))  py += 3;

	px = clamp(px, static_cast<int>(minX), static_cast<int>(maxX));
	py = clamp(py, static_cast<int>(minY), static_cast<int>(maxY));
}

void Game::DrawSnowball(int x, int y)
{
	gfx.PutPixel(x - 2, y - 4, 255, 255, 255);
	gfx.PutPixel(x - 1, y - 4, 255, 255, 255);
	gfx.PutPixel(x, y - 4, 255, 255, 255);
	gfx.PutPixel(x + 1, y - 4, 255, 255, 255);
	gfx.PutPixel(x + 2, y - 4, 255, 255, 255);
	gfx.PutPixel(x - 3, y - 3, 255, 255, 255);
	gfx.PutPixel(x - 2, y - 3, 168, 183, 255);
	gfx.PutPixel(x - 1, y - 3, 168, 183, 255);
	gfx.PutPixel(x, y - 3, 168, 183, 255);
	gfx.PutPixel(x + 1, y - 3, 168, 183, 255);
	gfx.PutPixel(x + 2, y - 3, 168, 183, 255);
	gfx.PutPixel(x + 3, y - 3, 255, 255, 255);
	gfx.PutPixel(x - 4, y - 2, 255, 255, 255);
	gfx.PutPixel(x - 3, y - 2, 168, 183, 255);
	gfx.PutPixel(x - 2, y - 2, 168, 183, 255);
	gfx.PutPixel(x - 1, y - 2, 128, 149, 255);
	gfx.PutPixel(x, y - 2, 128, 149, 255);
	gfx.PutPixel(x + 1, y - 2, 128, 149, 255);
	gfx.PutPixel(x + 2, y - 2, 168, 183, 255);
	gfx.PutPixel(x + 3, y - 2, 168, 183, 255);
	gfx.PutPixel(x + 4, y - 2, 255, 255, 255);
	gfx.PutPixel(x - 4, y - 1, 255, 255, 255);
	gfx.PutPixel(x - 3, y - 1, 168, 183, 255);
	gfx.PutPixel(x - 2, y - 1, 128, 149, 255);
	gfx.PutPixel(x - 1, y - 1, 128, 149, 255);
	gfx.PutPixel(x, y - 1, 77, 106, 255);
	gfx.PutPixel(x + 1, y - 1, 128, 149, 255);
	gfx.PutPixel(x + 2, y - 1, 128, 149, 255);
	gfx.PutPixel(x + 3, y - 1, 168, 183, 255);
	gfx.PutPixel(x + 4, y - 1, 255, 255, 255);
	gfx.PutPixel(x - 4, y, 255, 255, 255);
	gfx.PutPixel(x - 3, y, 168, 183, 255);
	gfx.PutPixel(x - 2, y, 128, 149, 255);
	gfx.PutPixel(x - 1, y, 77, 106, 255);
	gfx.PutPixel(x, y, 77, 106, 255);
	gfx.PutPixel(x + 1, y, 77, 106, 255);
	gfx.PutPixel(x + 2, y, 128, 149, 255);
	gfx.PutPixel(x + 3, y, 168, 183, 255);
	gfx.PutPixel(x + 4, y, 255, 255, 255);
	gfx.PutPixel(x - 4, y + 1, 255, 255, 255);
	gfx.PutPixel(x - 3, y + 1, 168, 183, 255);
	gfx.PutPixel(x - 2, y + 1, 128, 149, 255);
	gfx.PutPixel(x - 1, y + 1, 128, 149, 255);
	gfx.PutPixel(x, y + 1, 77, 106, 255);
	gfx.PutPixel(x + 1, y + 1, 128, 149, 255);
	gfx.PutPixel(x + 2, y + 1, 128, 149, 255);
	gfx.PutPixel(x + 3, y + 1, 168, 183, 255);
	gfx.PutPixel(x + 4, y + 1, 255, 255, 255);
	gfx.PutPixel(x - 4, y + 2, 255, 255, 255);
	gfx.PutPixel(x - 3, y + 2, 168, 183, 255);
	gfx.PutPixel(x - 2, y + 2, 168, 183, 255);
	gfx.PutPixel(x - 1, y + 2, 128, 149, 255);
	gfx.PutPixel(x, y + 2, 128, 149, 255);
	gfx.PutPixel(x + 1, y + 2, 128, 149, 255);
	gfx.PutPixel(x + 2, y + 2, 168, 183, 255);
	gfx.PutPixel(x + 3, y + 2, 168, 183, 255);
	gfx.PutPixel(x + 4, y + 2, 255, 255, 255);
	gfx.PutPixel(x - 3, y + 3, 255, 255, 255);
	gfx.PutPixel(x - 2, y + 3, 168, 183, 255);
	gfx.PutPixel(x - 1, y + 3, 168, 183, 255);
	gfx.PutPixel(x, y + 3, 168, 183, 255);
	gfx.PutPixel(x + 1, y + 3, 168, 183, 255);
	gfx.PutPixel(x + 2, y + 3, 168, 183, 255);
	gfx.PutPixel(x + 3, y + 3, 255, 255, 255);
	gfx.PutPixel(x - 2, y + 4, 255, 255, 255);
	gfx.PutPixel(x - 1, y + 4, 255, 255, 255);
	gfx.PutPixel(x, y + 4, 255, 255, 255);
	gfx.PutPixel(x + 1, y + 4, 255, 255, 255);
	gfx.PutPixel(x + 2, y + 4, 255, 255, 255);
}

void Game::LaunchSnowball(float speed)
{
	if (!snowballLaunched)
	{
		snowballLaunched = true;

		const float angle = 3.14159f / 4.0f;

		x = 10.0f;
		y = 300.0f;

		vx = speed * cosf(angle);
		vy = -speed * sinf(angle);
	}
}

bool Game::ComputeRequiredSpeedForTarget(float &outSpeed)
{
	const float x0 = x;
	const float y0 = y;
	const float xt = static_cast<float>(px);
	const float yt = static_cast<float>(py);

	const float angle = 3.14159f / 4.0f;
	const float cosT = cosf(angle);
	const float sinT = sinf(angle);
	const float tanT = tanf(angle);

	const float dx = xt - x0;
	const float dy = yt - y0;

	if (dx <= 0.0f) return false;

	const float denom = dy + dx * tanT;
	if (denom <= 0.001f) return false;

	const float v0sq = (g * dx * dx) / (2.0f * cosT * cosT * denom);
	if (!(v0sq > 0.0f)) return false;

	outSpeed = sqrtf(v0sq);
	return true;
}

void Game::DrawPlayerRed(int x, int y)
{
	const int r = 4;
	for (int dx = -r; dx <= r; dx++) if (dx != 0) gfx.PutPixel(px + dx, py, 255, 0, 0);
	for (int dy = -r; dy <= r; dy++) if (dy != 0) gfx.PutPixel(px, py + dy, 255, 0, 0);
}

void Game::ComposeFrame()
{
	if (!snowballLaunched) DrawPlayer(px, py);
	else DrawPlayerSelect(px, py);

	DrawSnowball(static_cast<int>(x), static_cast<int>(y));

	if (invalidTargetTimer > 0)
	{
		DrawPlayerRed(px, py);
	}
}