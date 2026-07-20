#include<iostream>
using namespace std;

int main(){
    int arr[6] = {1,3,2,4,5,6};
    int n = sizeof(arr)/sizeof(arr[0]);
    int max = arr[0];
    for(int i = 0; i < n; i++){
        if(arr[i] > max)
            max = arr[i];
    }
    cout << "The Largest element is: "<<max;
    return 0;
}