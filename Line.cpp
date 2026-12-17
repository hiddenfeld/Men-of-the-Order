#include "Line.hpp"

Line::Line(const double& _x1, const double& _y1, const double& _x2, const double& _y2)
    :   x1(_x1),
        y1(_y1),
        x2(_x2),
        y2(_y2)
{

};

bool Line::intersects(const Line& p_line) {
    Graph gA( x1, y1, x2, y2 );
    Graph gB( p_line.x1, p_line.y1, p_line.x2, p_line.y2 );
    // There is no need for further checks if the lines' graphs do not intersect
    if (!gA.intersects(gB)) {
        return false;
    }
    // Determine the intersection's coordinates
    std::pair<double, double> intersection = gA.intersectionWith(gB);
    // Is the intersection out of bounds, somewhere in infinity ?
    if (isnan(intersection.first)) {
        return false;
    }
    if (isnan(intersection.second)) {
        return false;
    }
    // Check if the intersection lies on the first line and not just on the first graph
    if (!pointOfGraphColinearToThisLineIsContainedInLine(intersection.first, intersection.second)) {
        return false;
    }
    // Check if the intersection lies on the second line aswell and not just on the second graph
    if (!p_line.pointOfGraphColinearToThisLineIsContainedInLine(intersection.first, intersection.second)) {
        return false;
    }
    // All checks complete. It is now certain, that the intersection lies on both lines and the lines truly intersect.
    return true;
};

///////// ////////////////////////////////////////////////////////////////////////////////////////////////
// When considering to call this function:
// Beware: Always call Line::intersects(Line&) first to make sure this function provides a valid result
std::pair<double, double> Line::intersectionWith(const Line& p_line) const {
    Graph gA(x1, y1, x2, y2);
    Graph gB(p_line.x1, p_line.y1, p_line.x2, p_line.y2);
    // Determine the intersection's coordinates
    return gA.intersectionWith(gB);
};
/////////////////////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////
// Check if a point which was already determined as a point,
// which lies on the graph that is colinear to this line,
// lies on this line
bool Line::pointOfGraphColinearToThisLineIsContainedInLine(const double& p_px, const double& p_py) const {
    if (x1 < x2) {
        if (p_px < x1) {
            return false;
        }
        if (p_px > x2) {
            return false;
        }
    } else {
        // Is it a vertical line ?
        if (x1 == x2) {
            // Check with the y coordinates then
            if (y1 < y2) {
                if (p_py < y1) {
                    return false;
                }
                if (p_py > y2) {
                    return false;
                }
            } else {
                if (p_py > y1) {
                    return false;
                }
                if (p_py < y2) {
                    return false;
                }
            }
        } else {
            if (p_px > x1) {
                return false;
            }
            if (p_px < x2) {
                return false;
            }
        }
    }
    // All checks complete. It is now certain, that the point lies on this line (provided it lies on the graph of this line)
    return true;
};
/////////////////////////////////////////////////////////////////////////////////////////////////////////

double Line::distanceTo(const std::pair<int, int>& _position) const {
    Graph graphColinearToLine{ x1, y1, x2, y2 };
    Graph orthogonalThroughPoint{ graphColinearToLine.determineOrthogonalGraph().determineParallelGraphThroughPoint( _position.first, _position.second ) };
    std::pair<double, double> pointOnCollinearGraphClosestToTheTransferredPosition{ graphColinearToLine.intersectionWith( orthogonalThroughPoint ) };
    if (this->pointOfGraphColinearToThisLineIsContainedInLine(
            pointOnCollinearGraphClosestToTheTransferredPosition.first,
            pointOnCollinearGraphClosestToTheTransferredPosition.second )) {
        return sqrt(  pow( pointOnCollinearGraphClosestToTheTransferredPosition.first  - _position.first , 2 )
                    + pow( pointOnCollinearGraphClosestToTheTransferredPosition.second - _position.second, 2 ) );
    }
    return 9999;
};

double Line::distanceTo(const double& _x, const double& _y) const {
    Graph graphColinearToLine{ x1, y1, x2, y2 };
    Graph orthogonalThroughPoint{ graphColinearToLine.determineOrthogonalGraph().determineParallelGraphThroughPoint( _x, _y ) };
    std::pair<double, double> pointOnCollinearGraphClosestToTheCollisionPoint{ graphColinearToLine.intersectionWith( orthogonalThroughPoint ) };
    if (this->pointOfGraphColinearToThisLineIsContainedInLine(
            pointOnCollinearGraphClosestToTheCollisionPoint.first,
            pointOnCollinearGraphClosestToTheCollisionPoint.second )) {
        return sqrt(  pow( pointOnCollinearGraphClosestToTheCollisionPoint.first  - _x, 2 )
                    + pow( pointOnCollinearGraphClosestToTheCollisionPoint.second - _y, 2 ));
    }
    return 9999;
};
