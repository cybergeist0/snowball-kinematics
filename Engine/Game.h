/****************************************************************************************** 
 *	Chili DirectX Framework Version 16.07.20											  *	
 *	Game.h																				  *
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
#pragma once

#include "Keyboard.h"
#include "Mouse.h"
#include "Graphics.h"

class Game
{
public:
	Game(class MainWindow& wnd);
	Game(const Game&) = delete;
	Game& operator=(const Game&) = delete;
	void Go();
private:
	void ComposeFrame();
	void UpdateModel();
	/********************************/
	/*  User Functions              */
	void DrawPlayer(int x, int y);
	void DrawPlayerSelect(int x, int y);
	void DrawPlayerRed(int x, int y);
	void HandlePlayerPos();
	void DrawSnowball(int x, int y);
	void LaunchSnowball(float speed);
	bool ComputeRequiredSpeedForTarget(float &outSpeed); // helper
	void HandleSnowballPos();
	/********************************/
private:
	MainWindow& wnd;
	Graphics gfx;
	/********************************/
	/*  User Variables              */
	bool snowballLaunched = false;
	float vx = 0.0f;
	float vy = 0.0f;
	const float g = 9.8f * 50; // pixels / s ** 2
	float x = 10.0f; // snowball x0
	float y = 300.0f; // snowball y0
	int snowballSize = 5;
	int px = 600; // crosshair x
	int py = 400; // crosshair y
	int pSize = 5;
	bool spacePressed = false;
	int invalidTargetTimer = 0; // for no sol.
	/********************************/
};
