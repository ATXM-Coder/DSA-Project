#include <iostream>
using namespace std;

/*
   Q1 – Arrays and Searching
  

 Q1.A.1
 Contiguous memory allocation means storing elements in consecutive memory locations.
 Arrays use this so that accessing any element is fast using index calculation.
 Advantage: O(1) access time because address = base + index * size.

 Q1.A.2
 Memory leak occurs when dynamically allocated memory is not freed using delete.
 Example: int* arr = new int[10]; and forgetting delete[] arr; causes leak.

 Q1.A.3
 Static array has fixed size at compile time.
 Dynamic array size is allocated at runtime using new.
 Fixed size matters because it cannot grow/shrink.

 Q1.A.4
 Array access is O(1) because elements are directly indexed.
 Linked list is not O(1) because we must traverse nodes sequentially.

*/

// Linear Search
int linearSearch(int arr[], int size, int key) {
    for(int i = 0; i < size; i++) {
        if(arr[i] == key)
            return i;
    }
    return -1;
}

// Min and Max in one loop
void findMinMax(int arr[], int size, int &minVal, int &maxVal) {
    minVal = maxVal = arr[0];
    for(int i = 1; i < size; i++) {
        if(arr[i] < minVal) minVal = arr[i];
        if(arr[i] > maxVal) maxVal = arr[i];
    }
}

/*
   Q2 – Bubble Sort
   

 Q2.A.1
 Bubble Sort compares adjacent elements and swaps them if out of order.
 After each pass, largest element moves to the end like a bubble rising.

 Q2.A.2
 Best: O(n) (with optimization)
 Average: O(n^2)
 Worst: O(n^2)
 If already sorted and flag used → O(n)

 Q2.A.3
 Selection Sort is generally preferred for fewer swaps./ Bubble Sort is easier to implement and good for small datasets.

*/

void bubbleSort(int arr[], int size, int &swapCount) {
    swapCount = 0;
    for(int i = 0; i < size - 1; i++) {
        bool swapped = false;

        cout << "Pass " << i+1 << ": ";

        for(int j = 0; j < size - i - 1; j++) {
            if(arr[j] > arr[j+1]) {
                swap(arr[j], arr[j+1]);
                swapCount++;
                swapped = true;
            }
        }

        for(int k = 0; k < size; k++) {
            cout << arr[k] << " ";
        }
        cout << endl;

        if(!swapped) break;
    }
}

/*
   Q3 – Binary Search
  

 Q3.A.1
 Array must be sorted for Binary Search to work.

 Q3.A.2
 low=0 high=7 mid=3 → arr[3]=12
 low=4 high=7 mid=5 → arr[5]=23 (found)

 Q3.A.3
 Binary Search: O(log n)
 Linear Search: O(n)
 Binary is faster because it halves search space each time.

*/

int binarySearch(int arr[], int size, int key, int &iterations) {
    int low = 0, high = size - 1;
    iterations = 0;

    while(low <= high) {
        iterations++;
        int mid = (low + high) / 2;

        if(arr[mid] == key)
            return mid;
        else if(arr[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

/* 
   Q4 – Big O
  

 Q4.A.1
 Big O describes algorithm efficiency in terms of input size.
 We use it instead of seconds because hardware differs.

 Q4.A.2
 Big O = worst case
 Omega = best case
 Theta = exact bound
 Analogy: Travel time depending on traffic.

 Q4.A.3
 Fastest → Slowest:
 O(1), O(log n), O(n), O(n log n), O(n^2)

 Q4.A.4
 Space complexity measures extra memory used.
 Temporary array of size n → O(n)

 Q4.A.5
 Incorrect. For large n, O(n log n) will always outperform O(n^2).

*/

void nestedLoop(int arr[], int n) {
  for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            cout << arr[i] << " ";
        }
    }
}

// Single loop 
void singleLoop(int arr[], int n) {
    for(int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
}


bool checkArrays(int A[], int B[], int n) {
    for(int i = 0; i < n; i++) {
        bool found = false;
        for(int j = 0; j < n; j++) {
            if(A[i] == B[j]) {
                found = true;
                break;
            }
        }
        if(!found) return false;
    }
    return true;
}


/*
   Q5 – Linked List
  

 Q5.A.1
 Linked list stores nodes with pointers, not contiguous like arrays.

 Q5.A.2
 Insert head: O(1)
 Insert tail: O(n) Delete: O(n)

 Q5.A.3
 Not deleting node causes memory leak.

*/

struct Node {
    int data;
    Node* next;
};

class LinkedList {
private:
    Node* head;

public:
    LinkedList() {
        head = nullptr;
    }

    void insertAtHead(int val) {
        Node* newNode = new Node();
        newNode->data = val;
        newNode->next = head;
        head = newNode;
    }

    void insertAtTail(int val) {
        Node* newNode = new Node();
        newNode->data = val;
        newNode->next = nullptr;

        if(head == nullptr) {
            head = newNode;
            return;
        }

        Node* temp = head;
        while(temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    void deleteByValue(int val) {
        if(head == nullptr) return;

        if(head->data == val) {
            Node* temp = head;
            head = head->next;
            delete temp;
            return;
        }

        Node* temp = head;
        while(temp->next != nullptr && temp->next->data != val) {
            temp = temp->next;
        }

        if(temp->next == nullptr) {
            cout << "Value not found\n";
            return;
        }

        Node* delNode = temp->next;
        temp->next = temp->next->next;
        delete delNode;
    }

    void display() {
        Node* temp = head;
        while(temp != nullptr) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }
};

int main() {

    // Q1
    int arr[10] = {4, 15, 7, 23, 1, 9, 42, 18, 6, 30};
    int index = linearSearch(arr, 10, 42);

    if(index != -1)
        cout << "42 found at index: " << index << endl;
    else
        cout << "42 not found\n";

    int minVal, maxVal;
    findMinMax(arr, 10, minVal, maxVal);
    cout << "Min: " << minVal << " Max: " << maxVal << endl;

    // Q2
    int arr2[] = {64, 34, 25, 12, 22, 11, 90};
    int size2 = 7, swaps;

    cout << "\nBefore Sorting: ";
    for(int i = 0; i < size2; i++) cout << arr2[i] << " ";
    cout << endl;

    bubbleSort(arr2, size2, swaps);

    cout << "Total swaps: " << swaps << endl;

    // Q3
    int arr3[] = {2,5,8,12,16,23,38,45,56,72};
    int iterations;

    int res = binarySearch(arr3, 10, 56, iterations);
    cout << "Index of 56: " << res << " Iterations: " << iterations << endl;

    res = binarySearch(arr3, 10, 100, iterations);
    cout << "Search 100: " << res << " Iterations: " << iterations << endl;

    // Q5
    LinkedList list;
    list.insertAtHead(10);
    list.insertAtHead(20);
    list.insertAtTail(30);
    list.insertAtTail(40);
    list.insertAtHead(50);

    cout << "\nList: ";
    list.display();

    list.deleteByValue(30);
    list.deleteByValue(100);

    cout << "After deletion: ";
    list.display();

    return 0;
}

// GitHub: https://github.com/YourUsername/YourRepoName