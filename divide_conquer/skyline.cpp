#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Building {
    int left;
    int right;
    int height;
};

vector<pair<int, int>> mergeSkyline(
    vector<pair<int, int>>& left,
    vector<pair<int, int>>& right) {

    vector<pair<int, int>> result;

    int i = 0, j = 0;
    int heightLeft = 0;
    int heightRight = 0;

    while (i < left.size() && j < right.size()) {

        if (left[i].first < right[j].first) {

            int x = left[i].first;
            heightLeft = left[i].second;
            int height = max(heightLeft, heightRight);

            if (result.empty() || result.back().second != height)
                result.push_back({x, height});

            i++;
        }

        else if (right[j].first < left[i].first) {

            int x = right[j].first;
            heightRight = right[j].second;
            int height = max(heightLeft, heightRight);

            if (result.empty() || result.back().second != height)
                result.push_back({x, height});

            j++;
        }

        else {

            int x = left[i].first;

            heightLeft = left[i].second;
            heightRight = right[j].second;

            int height = max(heightLeft, heightRight);

            if (result.empty() || result.back().second != height)
                result.push_back({x, height});

            i++;
            j++;
        }
    }

    while (i < left.size()) {

        int x = left[i].first;
        heightLeft = left[i].second;

        int height = max(heightLeft, heightRight);

        if (result.empty() || result.back().second != height)
            result.push_back({x, height});

        i++;
    }

    while (j < right.size()) {

        int x = right[j].first;
        heightRight = right[j].second;

        int height = max(heightLeft, heightRight);

        if (result.empty() || result.back().second != height)
            result.push_back({x, height});

        j++;
    }

    return result;
}

vector<pair<int, int>> getSkyline(
    vector<Building>& buildings,
    int low,
    int high) {

    // One building
    if (low == high) {

        vector<pair<int, int>> result;

        result.push_back({buildings[low].left,
                          buildings[low].height});

        result.push_back({buildings[low].right, 0});

        return result;
    }

    int mid = (low + high) / 2;

    vector<pair<int, int>> leftSkyline =
        getSkyline(buildings, low, mid);

    vector<pair<int, int>> rightSkyline =
        getSkyline(buildings, mid + 1, high);

    return mergeSkyline(leftSkyline, rightSkyline);
}

int main() {

    vector<Building> buildings = {
        {1, 5, 11},
        {2, 7, 6},
        {3, 9, 13},
        {12, 16, 7},
        {14, 25, 3},
        {19, 22, 18},
        {23, 29, 13},
        {24, 28, 4}
    };

    vector<pair<int, int>> skyline =
        getSkyline(buildings, 0, buildings.size() - 1);

    cout << "Skyline:\n";

    for (auto point : skyline) {
        cout << "[" << point.first
             << ", " << point.second << "]\n";
    }

    return 0;
}