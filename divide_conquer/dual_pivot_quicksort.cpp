#include <iostream>
#include <vector>
using namespace std;

void dualPivotQuickSort(vector<int>& a, int low, int high) {

    if (low >= high)
        return;

    // Make sure first pivot is smaller
    if (a[low] > a[high])
        swap(a[low], a[high]);

    int p = a[low];
    int q = a[high];

    int i = low + 1;
    int j = low + 1;
    int k = high - 1;

    while (j <= k) {

        if (a[j] < p) {
            swap(a[i], a[j]);
            i++;
            j++;
        }

        else if (a[j] > q) {

            while (a[k] > q && j < k)
                k--;

            swap(a[j], a[k]);
            k--;

            if (a[j] < p) {
                swap(a[i], a[j]);
                i++;
            }

            j++;
        }

        else {
            j++;
        }
    }

    // Put pivots in correct positions
    i--;
    k++;

    swap(a[low], a[i]);
    swap(a[high], a[k]);

    // Sort three parts
    dualPivotQuickSort(a, low, i - 1);
    dualPivotQuickSort(a, i + 1, k - 1);
    dualPivotQuickSort(a, k + 1, high);
}

int main() {

    vector<int> a = {4, 7, 2, 9, 1, 5};

    dualPivotQuickSort(a, 0, a.size() - 1);

    cout << "Sorted array: ";

    for (int x : a)
        cout << x << " ";

    cout << endl;

    return 0;
}