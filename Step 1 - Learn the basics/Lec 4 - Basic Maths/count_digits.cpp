#include<bits/stdc++.h>
using namespace std;
int main(){
    int num;
    cout << "Enter a number: ";
    int count = 0;
    cin >> num;
    while(num>0){
        num = num%10;
        count++;
    }
    cout << count;
    return 0;
}