#pragma once

#include <SDL3/SDL.h>
#include <vector>
#include <random>
#include "geometry.h"
#include "circle.h"


namespace gui
{
	constexpr int width = 720;
	constexpr int height = 720;
	constexpr int minDrawCoord = 100;

	constexpr int CircleVertex = 256;
	constexpr int nb_points = 256;

	constexpr float x_legend = 10.;
	constexpr float interline_legend = 10.;

	constexpr char* pointsLegend = "C: generate points";
	constexpr char* ritterLegend = "X: Ritter";
	constexpr char* minDiskILegend = "M: Welzl iteratif";
	constexpr char* minDiskLegend = "R: Welzl recursif";
	constexpr char* naiveLegend = "G: Naive";

	inline static SDL_Window* window = nullptr;
	inline static SDL_Renderer* renderer = nullptr;

	inline bool exit = false;

	inline static std::vector<geom::Point> points(nb_points);
	inline static geom::Circle circle;

	void createWindow(
		const char* name,
		const char* appversion,
		const char* appidentifier) noexcept;

	void destroyWindow() noexcept;

	void createRenderer() noexcept;
	void destroyRenderer() noexcept;

	void render() noexcept;

	void drawCircle(
		const geom::Circle& circle, 
		int r, 
		int g, 
		int b, 
		int alpha) noexcept;
	void PointRender(const geom::Point& point) noexcept;

	void processAppEvent(SDL_Event* event) noexcept;

	void drawLegend(float x, float y, const char* text, int r, int g, int b, int alpha) noexcept;
}