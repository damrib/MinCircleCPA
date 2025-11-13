#pragma once

#include <vector>
#include <random>
#include <SDL3/SDL_stdinc.h>
#include <numeric>
#include <iostream>
#include "geometry.h"
#include "droite.h"

namespace geom
{

	typedef std::pair<Point, double> Circle;

	Circle minCircle(std::vector<Point> points);

	bool InCircle(const Point& P, const Circle& c);
	Circle Ritter(std::vector<Point> points);

	Circle b_minidisk(std::vector<Point> P, std::vector<Point>& R);
	Circle minidisk(std::vector<Point> P);
	Circle MINIDISK(std::vector<Point>& points);

	Circle minidiskI(std::vector<Point>& v);
	Circle b_minidiskI1(
		std::vector<Point>::iterator first,
		std::vector<Point>::iterator last,
		Point p
		);
	Circle b_minidiskI2(
		std::vector<Point>::iterator first,
		std::vector<Point>::iterator last,
		Point p1, Point p2
		);

	Circle CircleCirconscrit(std::vector<Point> point);
}