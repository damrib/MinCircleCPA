#pragma once

#include "geometry.h"

namespace geom {

	struct Droite {
		double a, b, c;

		Droite(double a, double b, double c);

		Droite() = default;
	};

	Droite droiteNormale(const Point& A, const Point& B, const Point& M);
	Point  intersectDroite(const Droite& d1, const Droite& d2);

}