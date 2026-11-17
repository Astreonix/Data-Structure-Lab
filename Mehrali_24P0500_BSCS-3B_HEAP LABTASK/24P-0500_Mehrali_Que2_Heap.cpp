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


void buildHeap(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i);
    }
}

void heapSort(int arr[], int n) {
    buildHeap(arr, n);
    for (int last = n - 1; last > 0; last--) {
      
        int temp = arr[0];
        arr[0] = arr[last];
        arr[last] = temp;
        heapify(arr, last, 0);
    }
}

void printArray(int arr[], int n) {
    cout << "[ ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << "]" << endl;
}

int main() {
    int arr[8] = {14, 3, 27, 9, 21, 6, 30, 11};
    int n = 8;

   
    buildHeap(arr, n);
    cout << "(a) After buildHeap: ";
    printArray(arr, n);

    
    heapSort(arr, n);
    cout << "(b) After heapSort:  ";
    printArray(arr, n);

 
    int paper[8] = {30, 21, 27, 11, 3, 6, 14, 9};
    cout << "(c) Paper answer:    ";
    printArray(paper, n);

    int check[8] = {14, 3, 27, 9, 21, 6, 30, 11};
    buildHeap(check, n);
    bool same = true;
    for (int i = 0; i < n; i++) {
        if (check[i] != paper[i])
            same = false;
    }

    if (same)
        cout << "Paper answer and program output match." << endl;
    else
        cout << "They do not match, see my notes on the mistake." << endl;

    return 0;
}