#pragma once
#include <iostream>
#include <math.h>

struct Graph {

	bool verticalLine{ false };
	// f(x) = m * x + b
	double m;
	double b;

	Graph( double, double );
	Graph( double, double, double, double );
	Graph( bool, double );

	double y( double );
	bool intersects( Graph& );
	std::pair<double, double> intersectionWith( Graph& );
	Graph determineOrthogonalGraph();
	Graph determineParallelGraphThroughPoint( double, double );
};
/*
std::ostream& operator<< ( std::ostream& p_ostream, Graph& p_graph );
*/
