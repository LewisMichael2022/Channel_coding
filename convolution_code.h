#include<iostream>
#include<bitset>
#include<vector>
#include<limits>
#include <algorithm>
using namespace std;

int diff(bitset<2>&a,bitset<2>&b){//caluculate the difference between two bitsets
    bitset<2>c=a^b;
    return c.count();
}

template<size_t N>
bitset<2*N>convolution_encode(bitset<N>& data) {
    bitset<2*N>encoded_data;
    bitset<2> state; //register的狀態
    state[0]=0;
    state[1]=0;
    for (size_t i = 0; i < N; ++i) {
        bitset<2> encoded_bits;
        encoded_bits[0] = data[i] ^ state[0] ^ state[1]; //輸出的第一個bit
        encoded_bits[1] = data[i] ^ state[1];//輸出的第二個bit
        encoded_data[2*i]=encoded_bits[0];
        encoded_data[2*i+1]=encoded_bits[1];
        state[1] = state[0];
        state[0] = data[i];
    }
    return encoded_data;
}

template<size_t N>
bitset<N> viterbi_decode(bitset<2*N>& received_data) {
    //兩個bits一組
    vector<bitset<2>>received_pair_data;
    for(int i=0;i<2*N;i+=2){
        bitset<2>pair_data;
        pair_data[0]=received_data[i];
        pair_data[1]=received_data[i+1];
        received_pair_data.push_back(pair_data);
    }

    vector<bitset<2>> states = {
        bitset<2>("00"), bitset<2>("01"), bitset<2>("10"), bitset<2>("11")
    };//states of register
    vector<int>next1={0,2,0,2};
    vector<int>next2={1,3,1,3};
    //register在某個狀態的前一個狀態
    vector<vector<bitset<2>>>decode(4,vector<bitset<2>>(4));//表示catche的狀態轉會得到的碼字
    decode[0][0]=bitset<2>("00");//用字串初始化bitset會從最低位開始存，所以要以反過來的順序存
    decode[0][1]=bitset<2>("11");
    decode[1][2]=bitset<2>("01");
    decode[1][3]=bitset<2>("10");
    decode[2][0]=bitset<2>("11");
    decode[2][1]=bitset<2>("00");
    decode[3][2]=bitset<2>("10");
    decode[3][3]=bitset<2>("01");
    vector<vector<int>>dp(N+1,vector<int>(4,numeric_limits<int>::max()));
    for(int j=0;j<4;j++){
        dp[N][j]=0;
    }
    vector<vector<int>>next_state(N,vector<int>(4,-1));
    for(int i=N-1;i>=0;i--){
        for(int j=0;j<4;j++){
            int j1=next1[j];
            int loss1=dp[i+1][j1]+diff(received_pair_data[i],decode[j][j1]);
            int j2=next2[j];
            int loss2=dp[i+1][j2]+diff(received_pair_data[i],decode[j][j2]);
            dp[i][j]=min(loss1,loss2);
            next_state[i][j]=loss1<loss2?j1:j2;
        }
    }
    bitset<N>decoded_data;
    int state=0;//register起始狀態一定從00開始
    for(int i=0;i<N;i++){
        decoded_data[i]=states[next_state[i][state]][0];
        state=next_state[i][state];
    }
    return decoded_data;
}