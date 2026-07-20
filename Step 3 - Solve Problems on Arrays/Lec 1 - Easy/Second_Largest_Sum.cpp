//Better Approach
// #include<iostream>
// using namespace std;

// int main(){
//     int arr[6] = {1,3,2,4,5,6};
//     int n = sizeof(arr)/sizeof(arr[0]);
//     int max = arr[0];
//     for(int i = 0; i < n; i++){
//         if(arr[i] > max)
//             max = arr[i];
//     }
//     int secLar = -1;
//     for(int i = 0; i < n; i++){
//         if(arr[i] > secLar && arr[i] < max){
//             secLar = arr[i];
//         }
//     }
//     cout << "The Second Largest element is: "<<secLar;
//     return 0;
// }

//Optimal Solution

#include <iostream>
using namespace std;

vector<int> getSecondOrderElements(int n, vector<int> a) {
    
    int largest = INT_MIN;
    int secondLargest = INT_MIN;
    
    int smallest = INT_MAX;
    int secondSmallest = INT_MAX;
    
    for(int i = 0; i < n; i++) {

        if(a[i] > largest) {
            secondLargest = largest;
            largest = a[i];
        }
        else if(a[i] > secondLargest && a[i] != largest) {
            secondLargest = a[i];
        }

        if(a[i] < smallest) {
            secondSmallest = smallest;
            smallest = a[i];
        }
        else if(a[i] < secondSmallest && a[i] != smallest) {
            secondSmallest = a[i];
        }
    }
    
    return {secondLargest, secondSmallest};
}