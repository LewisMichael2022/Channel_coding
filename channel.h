#include<iostream>
#include<bitset>
#include<random>
#include<vector>
using namespace std;
template<size_t N>
bitset<N> gauss_channel(bitset<N>bitstream,double SNR){
    random_device rd;
    mt19937 gen(rd());
    double noise_power=sqrt(1/(SNR));
    normal_distribution<double>d(0,noise_power);
    for(int i=0;i<bitstream.size();i++){
        double res;
        if(bitstream[i]==0){
            res=-1+d(gen);
        }
        else{
            res=1+d(gen);
        }
        if(res>0){
            bitstream[i]=1;
        }
        else{
            bitstream[i]=0;

        }
    }
    return bitstream;
}


