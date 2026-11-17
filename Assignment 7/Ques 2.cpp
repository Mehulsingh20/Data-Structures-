#include <iostream>
#include <vector>
using namespace std;

void minMaxSelectionSort(vector<int>& arr) {
    int left = 0;
    int right = arr.size() - 1;

    while (left < right) {
        int minIdx = left;
        int maxIdx = left;

        for (int i = left; i <= right; i++) {
            if (arr[i] < arr[minIdx]) {
                minIdx = i;
            }
            if (arr[i] > arr[maxIdx]) {
                maxIdx = i;
            }
        }

        swap(arr[left], arr[minIdx]);

        if (maxIdx == left) {
            maxIdx = minIdx;
        }

        swap(arr[right], arr[maxIdx]);

        left++;
        right--;
    }
}

int main() {
    vector<int> arr = {23, 78, 45, 8, 32, 56, 1};

    minMaxSelectionSort(arr);

    for (int x : arr) {
        cout << x << " ";
    }
    cout << endl;
    return 0;
}