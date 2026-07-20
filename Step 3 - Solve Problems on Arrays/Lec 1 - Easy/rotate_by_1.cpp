#include <iostream>
using namespace std;

int main() {
    int arr[5];
    for(int i = 0; i < 5; i++){
        cin >> arr[i];
    }
    int temp = arr[0];
    for(int i = 1; i < 5; i++){
        arr[i-1] = arr[i];
    }
    arr[4] = temp;
    
    for(int i = 0; i < 5; i++){
        cout << arr[i] << " ";
    }

    return 0;
}