#include "Graph.hpp"

Graph::Graph( double _m, double _b )
 : m( _m ), b( _b ) {

};

Graph::Graph( double _x1, double _y1, double _x2, double _y2 ) {
    double xVector = _x2 - _x1;
    double yVector = _y2 - _y1;
    if (xVector == 0) {
        verticalLine = true;
        this->m = 0;
        this->b = _x1; // In this special case the xCoordinate is saved in the b variable for later special handling!
    } else {
        this->m = yVector / xVector;
        this->b = _y1 - this->m * _x1;
    }
};

Graph::Graph( bool p_verticalLine, double p_b ) {
    if (!p_verticalLine) {
        std::cout << "ERROR: Graph-Constructor for vertical lines used without sending the bool as true.\n";
    }
    verticalLine = true;
    m = 0;
    b = p_b;
};

double Graph::y( double _x ) {
    return m * _x + b;
};

bool Graph::intersects( Graph& _graph ) {
    // Special handling for vertical lines
    // If both graphs are actually vertical lines, they do not intersect
    // If one of the is a vertical line and the other one isn't, they do intersect
    if (verticalLine) {
        if (_graph.verticalLine) {
            return false;
        }
        return true;
    }
    if (_graph.verticalLine) {
        return true;
    }
    double mf = this->m;
    double bf = this->b;
    double mg = _graph.m;
    double bg = _graph.b;
    // The two graphs can't intersect if mf == mg && bf != bg;
    // Because then they are colinear
    // Colinear lines count as non-intersecting lines
    if (mf == mg) {
        return false;
    } else {
        return true;
    }
};

std::pair<double, double> Graph::intersectionWith( Graph& _graph ) {
    // Do this graph and the given graph not intersect ?
    if (!this->intersects( _graph )) {
        return std::pair<double, double>( -1, -1 );
    }
    if (verticalLine) {
        // Determine and return the intersection point
        double intersectionY = _graph.y( this->b );
        return std::pair<double, double>{ this->b, intersectionY };
    }
    if (_graph.verticalLine) {
        // Determine and return the intersection point
        double intersectionY = this->y( _graph.b );
        return std::pair<double, double>{ _graph.b, intersectionY };
    }
    // Determine and return the intersection point
    double intersectionX = ( _graph.b - this->b ) / ( this->m - _graph.m );
    return std::pair<double, double>{ intersectionX, this->y( intersectionX ) };
};

Graph Graph::determineOrthogonalGraph() {
    // Special handling for vertical line's graphs
    if (verticalLine) {
        return Graph( 0.0, 0.0 );
    } else {
        // Is it a horizontal line ?
        if (m == 0) {
            // Create a vertical line graph
            return Graph( true, 0.0 );
        }
    }
    return Graph( pow( ( m * -1 ), -1 ), b );
};

Graph Graph::determineParallelGraphThroughPoint( double _px, double _py ) {
    // Special handling for vertical lines
    if (verticalLine) {
        return Graph( true, _px );
    }
    return Graph( this->m, _py - this->m * _px );
};

/*
std::ostream& operator<< ( std::ostream& p_ostream, Graph& _graph ) {
    return p_ostream << "f(x) = " << _graph.m << " * x + " << _graph.b << std::endl;
};
*/
