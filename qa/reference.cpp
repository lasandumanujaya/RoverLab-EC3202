#include "../engine.h"
#include <iostream>
int main() {
    int op,arg;
    while(std::cin>>op>>arg){
        std::cout<<command(op,arg)<<",";
        for(int k=0; k<20; ++k) {
            int len=(k==2||k==4||k==6||k==12||k==19)?readState(k-1):(k==7||k==9||k==10)?26:1;
            for(int index=0;index<len;++index)std::cout<<readState(k,index)<<",";
        }
        std::cout<<"\n";
    }
}
