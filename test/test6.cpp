#include<cstdlib>
#include<iostream>
using namespace std;
int main(){
    //generate random nunbers of multiples of 5 in range [0, 50);
    for(int i = 0; i < 100; i++){
        cout<<((rand() %50)/5)*5<<endl;
    }
}
