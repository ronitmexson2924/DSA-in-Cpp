#include<bits/stdc++.h>
using namespace std;
int main(){
    int num;
    cout << "Enter a number: ";
    cin >> num;
    int last_digit;
    while(num>0){
        last_digit = num%10;
        cout << last_digit;
        num = num/10;
    }
    while(num < 0){
        last_digit = num%10;
        cout << last_digit;
        num = num/10; 
    }
    return 0;
}