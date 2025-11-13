#include "circle.h"

geom::Circle Circonscrit(const geom::Point& A, const geom::Point& B, const geom::Point& C)
{
	geom::Point ABmid = geom::middlePoint(A, B);
	geom::Point BCmid = geom::middlePoint(B, C);

	// droite 
	auto ABnormale = geom::droiteNormale(A, B, ABmid);
	auto BCnormale = geom::droiteNormale(B, C, BCmid);

	// inter entre droite, inter en B
	geom::Point Center = geom::intersectDroite(ABnormale, BCnormale);

	return geom::Circle(Center, SDL_sqrt(geom::distSQ(Center, B)));
}

geom::Circle geom::minCircle(std::vector<Point> points)
{
	if (points.size() <= 0)
		return Circle(Point(0., 0.), 0.);

	Point center;
	double radiusSquared;

	for (Point p : points)
	{
		for (Point q : points)
		{
			center = middlePoint(p, q);
			radiusSquared = distSQ(p, q) * .25;
			bool inCircle = true;

			for (Point m : points)
			{
				if (distSQ(m, center) > radiusSquared && (m != p && m != q) )
				{
					inCircle = false;
					break;
				}
			}

			if (inCircle)
			{
				return Circle(center, std::sqrt(radiusSquared));
			}

		}
	}

	double resRadius = DBL_MAX;
	Circle res;
	for (int i = 0; i < points.size(); ++i)
	{
		for (int j = 0; j < points.size(); ++j)
		{
			for (int k = 0; k < points.size(); ++k)
			{
				Point p = points[i], q = points[j], m = points[k];
				double eps = 1e-6;
				if (i == j || i == k || j == k ) continue;

				Circle circonscrit = Circonscrit(p, q, m);

				//circonscrit.second correspond au rayon du cercle
				if (circonscrit.second >= resRadius) continue;
				else {
					//std::cout << circonscrit.second << std::endl;
				}

				bool inCircle = true;
				for (const Point& a : points)
				{
					if ( ! InCircle(a, circonscrit) && (a != p && a != q && a != m) )
					{
						inCircle = false;
						break;
					}
				}

				if ( inCircle && circonscrit.second < resRadius) {
					res = circonscrit;
					resRadius = res.second;
				}

			}
		}
	}
	return res;
}

bool geom::InCircle(const geom::Point& P, const geom::Circle& c) 
{
	return distSQ(P, c.first) <= c.second * c.second  /*+ 1e-6 */;
}

geom::Circle geom::Ritter(std::vector<geom::Point> points) {

	std::vector<Point>::iterator P = points.end() - 1;
	double max_dist = 0.0;
	P = FartherPoint(points, *P, &max_dist);
	Point tmp = *P;
	points.erase(P);

	max_dist = 0.f;
	std::vector<Point>::iterator Q = FartherPoint(points, tmp, &max_dist);

	Point center = middlePoint(tmp, *Q);
	max_dist = SDL_sqrt(max_dist) / 2.f;

	points.erase(Q);

	while (points.size() > 0)
	{
		P = points.end() - 1;
		if ( !InCircle(*P, Circle(center, max_dist) ))
		{
			double d = SDL_sqrt(distSQ(*P, center));
			max_dist = 0.5f * (d + max_dist);
			double alpha = max_dist / d;
			double beta = 1 - alpha;
			center.first = alpha * center.first + beta * P->first;
			center.second = alpha * center.second + beta * P->second;
		}
		points.pop_back();
	}

	return Circle(center, max_dist);
}

geom::Point EraseRandomPoint(std::vector<geom::Point>& points)
{
	geom::Point res;

	if (points.size() == 1)
	{
		res = points[0];
		points.pop_back();
	}
	else
	{
		std::random_device rd;
		std::mt19937 gen(rd());
		std::uniform_int_distribution<> dis(0, points.size() - 1);

		auto index = dis(gen);
		res = points[index];
		auto it = std::next(points.begin(), index);
		points.erase(it);
	}

	return res;
}

geom::Circle geom::CircleCirconscrit(std::vector<geom::Point> point) {
	if (point.size() == 0)
		return Circle(Point(0., 0.), 0.);

	if (point.size() == 1)
		return Circle(point[0], 0.);

	if (point.size() == 2)
		return Circle(middlePoint(point[0], point[1]), SDL_sqrt(distSQ(point[0], point[1])) / 2.);

	Point A = point[0], B = point[1], C = point[2];
	return Circonscrit(A, B, C);
}

geom::Circle geom::b_minidisk(std::vector<geom::Point> points, std::vector<geom::Point>& R)
{

	if (points.empty() || R.size() == 3)
	{
		return CircleCirconscrit(R);
	}

	Point p = EraseRandomPoint(points);
	Circle D = b_minidisk(points, R);
	if (!InCircle(p, D))
	{
		R.push_back(p);
		Circle new_circle = b_minidisk(points, R);
		R.pop_back();

		if (new_circle.second > D.second)
			D = new_circle;
	}

	return D;
}

geom::Circle geom::minidisk(std::vector<geom::Point> points)
{
	if (points.empty())
	{
		return Circle(Point(0., 0.), 0.);
	}

	Point p = EraseRandomPoint(points);
	Circle D = minidisk(points);
	if (!InCircle(p, D))
	{
		std::vector<Point> S = std::vector<Point>(0);
		S.emplace_back(p);

		D = b_minidisk(points, S);
	}
	return D;
}

geom::Circle geom::MINIDISK(std::vector<geom::Point>& points)
{
	std::vector<Point> hull = convexHull(points);
	return minidisk(hull);
}

void shuffleVector(std::vector<geom::Point>::iterator first, std::vector<geom::Point>::iterator last)
{

	std::random_device rd;
	std::mt19937 gen(rd());

	std::shuffle(first, last, gen);
}

geom::Circle geom::b_minidiskI1(
	std::vector<geom::Point>::iterator first,
	std::vector<geom::Point>::iterator last,
	geom::Point p
	) {

	
	shuffleVector(first, last);

	auto end = first;

	auto compute_circle = [&](Circle acc, const Point& q) {
		if (!InCircle(q, acc))
			acc = b_minidiskI2(first, end, p, q);
		end = std::next(end);
		return acc;
	};

	return std::accumulate(first, last, Circle(p, 0.), compute_circle);
}

geom::Circle geom::b_minidiskI2(
	std::vector<geom::Point>::iterator first,
	std::vector<geom::Point>::iterator last,
	geom::Point p1, geom::Point p2
) 
{

	shuffleVector(first, last);

	auto compute_circle = [&](Circle acc, const Point& q) {
		if (!InCircle(q, acc))
			acc = Circonscrit(p1, p2, q);
		return acc;
	};

	return std::accumulate(first, 
		last, 
		Circle(middlePoint(p1, p2), SDL_sqrt(distSQ(p1, p2)) / 2.), 
		compute_circle);
}

geom::Circle geom::minidiskI(std::vector<geom::Point>& v)
{
	
	shuffleVector(v.begin(), v.end());

	Circle res(Point(0., 0.), 0.);
	auto end = v.begin();

	for (const auto& p : v)
	{
		if (!InCircle(p, res))
			res = b_minidiskI1(v.begin(), end, p);
		end = std::next(end);
	}

	return res;
}