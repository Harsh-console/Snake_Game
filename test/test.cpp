#include<iostream>
using namespace std;
class A{
    public:
        int data1;
        int data2;
        A(int x, int y){
            this->data1 = x;
            this->data2 = y;
        }
};
int main(){
    A a{1, 2};
    cout<<"data = ("<<a.data1<<","<<a.data2<<")"<<endl;
}
