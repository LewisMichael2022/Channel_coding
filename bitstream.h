#include<iostream>
#include<bitset>
#include<random>
#include<fstream>
#include<string>
#include<vector>
using namespace std;
template<size_t N>
bitset<N>gen_bitstream(){
    bitset<N>bitstream;
    random_device rd;
    mt19937 gen(rd()); // Seed the generator
    uniform_int_distribution<> distr(0, 1); // Define the range
    for(int i = 0; i < N; ++i) {
        bitstream[i] = distr(gen); // Generate a random bit (0 or 1) and append to the bitstream
    }
    return bitstream;
}
string rev(string s){
    string res;
    for(int i=s.size()-1;i>=0;i--){
        res+=s[i];
    }
    return res;
}
template<size_t N>
bitset<N>Interleaving(bitset<N>&data,int window_size){
    bitset<N>res;
    vector<vector<bool>>temp;
    int col=0;
    vector<bool>temp_bit(window_size);
    for(int i=0;i<N;i++){
        temp_bit[col]=data[i];
        if(col==window_size-1){
            temp.push_back(temp_bit);
            col=0;
            temp_bit=vector<bool>(window_size);
        }
        else{
            col++;
        }
    }
    for(int j=0;j<window_size;j++){
        for(int i=0;i<temp.size();i++){
            res[j*temp.size()+i]=temp[i][j];
        }
    }
    return res;
}

template<size_t N>
bitset<N>deInterleaving(bitset<N>&data,int window_size){
    if (window_size <= 0 || (window_size & (window_size - 1)) != 0) {
        throw invalid_argument("window_size must be a power of 2");
    }
    bitset<N>res;
    int row_size=N/window_size;
    vector<vector<bool>>temp;
    int row=0;
    vector<bool>temp_bit(row_size);
    for(int i=0;i<N;i++){
        temp_bit[row]=data[i];
        if(row==row_size-1){
            temp.push_back(temp_bit);
            temp_bit=vector<bool>(row_size);
            row=0;
        }
        else{
            row++;
        }
    }
    for(int j=0;j<window_size;j++){
        for(int i=0;i<row_size;i++){
            res[i*window_size+j]=temp[j][i];
        }
    }
    return res;
}

template<size_t N>
void saveBitsetToFile(const bitset<N>& bits, string filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Unable to open file: " + filename);
    }
    file << bits.to_string(); // Write the bitset to the file
    file.close();
}