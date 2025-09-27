#include <iostream>
#include <string>
#include<bitset>
#define generator_size 33
using namespace std;
// XOR 計算
string xorOperation(string a, string b) {
    string result = "";
    int n = b.length();
    for (int i = 1; i < n; i++) {
        result += (a[i] == b[i]) ? '0' : '1';
    }
    return result;
}

// mod 2 除法計算
string mod2div(string dividend, string divisor) {
    int pick = divisor.length();
    string tmp = dividend.substr(0, pick);

    while (pick < dividend.length()) {
        if (tmp[0] == '1') {
            tmp = xorOperation(divisor, tmp) + dividend[pick];
        } else {
            tmp = xorOperation(string(pick, '0'), tmp) + dividend[pick];
        }
        pick++;
    }

    if (tmp[0] == '1') {
        tmp = xorOperation(divisor, tmp);
    } else {
        tmp = xorOperation(string(pick, '0'), tmp);
    }

    return tmp;
}

// CRC 編碼
template<size_t length>
bitset<length+generator_size-1>encodeCRC(bitset<length> bitstream, string generator) {
    string data="";
    for(int i=0;i<length;i++){
        data+=to_string(bitstream[i]);
    }
    int m = generator.length();
    string appendedData = data + string(m-1,'0');
    string remainder = mod2div(appendedData, generator);
    string res=data + remainder;
    bitset<length+generator_size-1>res_bit;
    for(int i=0;i<length+generator_size;i++){
        res_bit[i]=res[i]-'0';
    }
    return res_bit;
}

// CRC 解碼
template<size_t length>
bool decodeCRC(bitset<length>& encodedData, const string& divisor) {
    string s="";
    for(int i=0;i<length;i++){
        s+=to_string(encodedData[i]);
    }
    string remainder = mod2div(s, divisor);
    for(int i=0;i<remainder.size();i++){
        if(remainder[i]!='0'){
            return 0;   // 若餘數不為 0，表示有錯誤
        }

    }
    return 1;  // 若餘數為 0，表示無錯誤
}