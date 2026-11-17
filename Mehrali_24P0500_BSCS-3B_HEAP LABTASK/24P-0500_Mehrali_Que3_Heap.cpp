/*
   Cost of my method (build max-heap, then remove the top 5 times):
       buildHeap = O(n), 5 removals = O(k log n), so total O(n + k log n)
       with k = 5 this is basically O(n)

   Cost of full sorting: O(n log n)

   Why mine wins: we only need 5 scores, so we skip the work of ordering
   the other 10 scores that nobody asked for.
*/

#include<iostream>
using namespace std;

void heapify(int arr[], int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest])
        largest = left;
    if (right < n && arr[right] > arr[largest])
        largest = right;

    if (largest != i) {
        int temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;
        heapify(arr, n, largest);
    }
}

int main() {
    int scores[15] = {56, 88, 72, 95, 63, 81, 47, 90, 77, 69, 84, 58, 92, 66, 73};
    int n = 15;

    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(scores, n, i);
    }

    cout << "Top 5 scores: ";
    for (int count = 0; count < 5; count++) {
        cout << scores[0] << " ";   // root is always the biggest

      
        scores[0] = scores[n - 1];
        n--;
        heapify(scores, n, 0);
    }
    cout << endl;

    return 0;
}