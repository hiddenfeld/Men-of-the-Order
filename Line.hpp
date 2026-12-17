#pragma once
#include <iostream>
#include "Graph.hpp"

struct Line {
	double x1;
	double y1;
	double x2;
	double y2;

	Line( const double&, const double&, const double&, const double& );

	bool intersects(const Line&);
	std::pair<double, double> intersectionWith(const Line&) const;
	bool pointOfGraphColinearToThisLineIsContainedInLine(const double&, const double&) const;
	double distanceTo(const std::pair<int, int>&) const;
	double distanceTo(const double&, const double&) const;
};
