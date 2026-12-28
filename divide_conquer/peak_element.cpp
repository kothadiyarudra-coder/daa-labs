#include <iostream>
#include <vector>
using namespace std;

int findPeak(vector<int>& a, int low, int high) {

    int n = a.size();

    int mid = (low + high) / 2;

    // Check if middle element is a peak
    bool leftOK = (mid == 0 || a[mid] >= a[mid - 1]);
    bool rightOK = (mid == n - 1 || a[mid] >= a[mid + 1]);

    if (leftOK && rightOK)
        return mid;

    // Peak must be on left side
    if (mid > 0 && a[mid - 1] > a[mid])
        return findPeak(a, low, mid - 1);

    // Peak must be on right side
    return findPeak(a, mid + 1, high);
}

int main() {

    vector<int> a = {1, 3, 20, 4, 1, 0};

    int index = findPeak(a, 0, a.size() - 1);

    cout << "Peak index = " << index << endl;
    cout << "Peak value = " << a[index] << endl;

    return 0;
}