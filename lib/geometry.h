#pragma once

#include <vector>
#include <list>
#include <algorithm>

namespace geom
{

	typedef std::pair<double, double> Point;

	double distSQ(const Point& P, const Point& Q);
	Point middlePoint(const Point& P, const Point& Q);

	std::vector<Point>::iterator FartherPoint(std::vector<Point>& points, const Point& P, double* dist);

    std::vector<Point> UpperHull(const std::vector<Point>& points);
    std::vector<Point> LowerHull(const std::vector<Point>& points);
    std::vector<Point> convexHull(std::vector<Point>& PointsSet);
}