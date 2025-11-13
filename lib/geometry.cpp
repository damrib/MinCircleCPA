#include "geometry.h"

double geom::distSQ(const geom::Point& P, const geom::Point& Q) 
{
	double alpha = P.first - Q.first;
	double beta = P.second - Q.second;
	return alpha * alpha + beta * beta;
}

geom::Point geom::middlePoint(const geom::Point& P, const geom::Point& Q) 
{
	return geom::Point((P.first + Q.first) / 2.0, (P.second + Q.second) / 2.0);
}

std::vector<geom::Point>::iterator geom::FartherPoint(std::vector<geom::Point>& points, const geom::Point& P, double* dist) {

	size_t ind = 0;
	for (int i = 0; i < points.size(); ++i) {
		double d = distSQ(P, points[i]);
		if (*dist < d) {
			*dist = d;
			ind = i;
		}
	}
	return points.begin() + ind;
}

bool rightTurn(const geom::Point& p1, const geom::Point& p2, const geom::Point& p3) {
    return (p1.first - p2.first) * (p3.second - p2.second) - (p1.second - p2.second) * (p3.first - p2.first) > 0;
}

std::vector<geom::Point> geom::UpperHull(const std::vector<geom::Point>& points) {

    std::vector<std::pair<double, double>> res = { points[0], points[1] };

    for (int i = 2; i < points.size(); ++i) {

        bool flag = true;
        while (res.size() > 1 && flag) {
            if (!rightTurn(res[res.size() - 2], res[res.size() - 1], points[i]))
                res.pop_back();
            else flag = false;
        }
        res.push_back(points[i]);

    }

    return res;
}

std::vector<geom::Point> geom::LowerHull(const std::vector<geom::Point>& points) {

    std::vector<Point> res = { points[points.size() - 1], points[points.size() - 2] };

    for (auto i = points.size() - 3; i >= 0; --i) {

        bool flag = true;
        while (res.size() > 1 && flag) {
            if (!rightTurn(res[res.size() - 2], res[res.size() - 1], points[i]))
                res.pop_back();
            else flag = false;
        }
        res.push_back(points[i]);

    }

    return res;

}

void concatenate(std::vector<geom::Point>& recipient, const std::vector<geom::Point>& v) {

    recipient.reserve(recipient.size() + v.size());
    for (int i = 1; i < v.size() - 1; ++i)
        recipient.push_back(v[i]);

}

// Normale algo

struct {

    bool operator()(geom::Point p1, geom::Point p2) {
        if (p1.first < p2.first) return true;
        return p1.first == p2.first && p1.second < p2.second;
    }

} customLess;

std::vector<geom::Point> geom::convexHull(std::vector<geom::Point>& PointsSet) {

    std::sort(PointsSet.begin(), PointsSet.end(), customLess);

    auto lowerHull(LowerHull(PointsSet));

    std::vector<Point> hull(UpperHull(PointsSet));

    concatenate(hull, lowerHull);

    return hull;
}