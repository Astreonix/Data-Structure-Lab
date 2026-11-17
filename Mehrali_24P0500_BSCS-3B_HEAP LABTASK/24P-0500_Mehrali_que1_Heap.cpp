#include<iostream>
#include<string>
using namespace std;


struct Patient {
    string name;
    int urgency;
};

Patient heapArr[20]; 
int heapSize = 0;


void insertPatient(string name, int urgency) {
    Patient p;
    p.name = name;
    p.urgency = urgency;

    heapArr[heapSize] = p;
    int i = heapSize;
    heapSize++;

    while (i > 0) {
        int parent = (i - 1) / 2;
        if (heapArr[parent].urgency < heapArr[i].urgency) {
            Patient temp = heapArr[parent];
            heapArr[parent] = heapArr[i];
            heapArr[i] = temp;
            i = parent;
        } else {
            break;
        }
    }
}


Patient treatNext() {
    Patient top = heapArr[0];
    heapSize--;
    heapArr[0] = heapArr[heapSize];

    int i = 0;
    while (true) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int largest = i;

        if (left < heapSize && heapArr[left].urgency > heapArr[largest].urgency)
            largest = left;
        if (right < heapSize && heapArr[right].urgency > heapArr[largest].urgency)
            largest = right;

        if (largest == i)
            break;

        Patient temp = heapArr[i];
        heapArr[i] = heapArr[largest];
        heapArr[largest] = temp;
        i = largest;
    }
    return top;
}

int main() {
    insertPatient("Ahmed", 4);
    insertPatient("Sara", 9);
    insertPatient("Bilal", 2);
    insertPatient("Fatima", 7);
    insertPatient("Usman", 9);
    insertPatient("Zainab", 5);
    insertPatient("Omar", 1);
    insertPatient("Hira", 8);

    cout << "Order in which the doctor treats patients:" << endl;
    int number = 1;
    while (heapSize > 0) {
        Patient p = treatNext();
        cout << number << ". " << p.name << " (urgency " << p.urgency << ")" << endl;
        number++;
    }

    cout << endl;
    cout << "Why heap? A heap fixes itself in O(log n) per new patient, "
         << "but sorting the whole list again each time costs O(n log n)." << endl;

    return 0;
}