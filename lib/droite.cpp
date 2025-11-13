#include "droite.h"

geom::Droite::Droite(double a, double b, double c)
{
	this->a = a;
	this->b = b;
	this->c = c;
}

geom::Droite geom::droiteNormale(const geom::Point& A, const geom::Point& B, const geom::Point& M)
{
	double a = B.first - A.first;
	double b = B.second - A.second;
	double c = -(a * M.first + b * M.second);
	return geom::Droite(a, b, c);
}

geom::Point geom::intersectDroite(const geom::Droite& d1, const geom::Droite& d2)
{
	double alpha = d2.a / d1.a;
	double y = (-d2.c + d1.c * alpha) / (d2.b - d1.b * alpha);
	double x = -(d1.c + d1.b * y) / d1.a;
	return geom::Point(x, y);
}