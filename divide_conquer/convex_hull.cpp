#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Point {
    int x, y;
};

int cross(Point O, Point A, Point B) {
    return (A.x - O.x) * (B.y - O.y)
         - (A.y - O.y) * (B.x - O.x);
}

vector<Point> convexHull(vector<Point> points) {
    int n = points.size();

    if (n <= 1)
        return points;

    sort(points.begin(), points.end(), [](Point a, Point b) {
        if (a.x == b.x)
            return a.y < b.y;
        return a.x < b.x;
    });

    vector<Point> hull;

    // Lower hull
    for (Point p : points) {
        while (hull.size() >= 2 &&
               cross(hull[hull.size() - 2],
                     hull[hull.size() - 1], p) <= 0) {
            hull.pop_back();
        }

        hull.push_back(p);
    }

    // Upper hull
    int lowerSize = hull.size();

    for (int i = n - 2; i >= 0; i--) {
        Point p = points[i];

        while (hull.size() > lowerSize &&
               cross(hull[hull.size() - 2],
                     hull[hull.size() - 1], p) <= 0) {
            hull.pop_back();
        }

        hull.push_back(p);
    }

    hull.pop_back();

    return hull;
}

int main() {
    vector<Point> points = {
        {0, 0},
        {1, 1},
        {2, 2},
        {0, 2},
        {2, 0}
    };

    vector<Point> hull = convexHull(points);

    cout << "Convex Hull:\n";

    for (Point p : hull) {
        cout << "(" << p.x << ", " << p.y << ")\n";
    }
    return 0;
}