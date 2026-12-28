#include <iostream>
#include <vector>
using namespace std;

int partitionArray(vector<int>& a, int low, int high) {
    int pivot = a[high];

    int i = low;

    for (int j = low; j < high; j++) {
        if (a[j] <= pivot) {
            swap(a[i], a[j]);
            i++;
        }
    }

    swap(a[i], a[high]);

    return i;
}

int quickSelect(vector<int>& a, int low, int high, int k) {

    if (low == high)
        return a[low];

    int pivotIndex = partitionArray(a, low, high);

    int rank = pivotIndex - low + 1;

    if (k == rank)
        return a[pivotIndex];

    else if (k < rank)
        return quickSelect(a, low, pivotIndex - 1, k);

    else
        return quickSelect(a, pivotIndex + 1, high, k - rank);
}

int main() {
    vector<int> a = {7, 10, 4, 3, 20, 15};

    int k = 3;

    int answer = quickSelect(a, 0, a.size() - 1, k);

    cout << k << "rd smallest element = "
         << answer << endl;

    return 0;
}