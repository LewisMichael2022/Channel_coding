#include<iostream>
#include<string>
#include"bitstream.h"
#include"CRC.h"
#include"channel.h"
#include"convolution_code.h"
using namespace std;
bool experiment(double SNR){
    const size_t length=1024;
    string polynomial="100000100110000010001110110110111"; // generator polynomial
    
    //source
    bitset<length>raw_message=gen_bitstream<length>();
    saveBitsetToFile(raw_message, "raw_message.txt");

    //CRC encoding
    bitset<length+generator_size-1> encoded_message1=encodeCRC(raw_message,polynomial);
    saveBitsetToFile(encoded_message1, "CRC_encoded_message.txt");

    //convolution encoding
    bitset<2*(length+generator_size-1)>encoded_message2=convolution_encode(encoded_message1);
    saveBitsetToFile(encoded_message2, "convolution_encoded_message.txt");

    //interleaving
    bitset<2*(length+generator_size-1)>encoded_message3=Interleaving(encoded_message2,4);
    saveBitsetToFile(encoded_message3, "interleaved_message.txt");
    
    //through channel
    bitset<2*(length+generator_size-1)>received_message=gauss_channel(encoded_message3,SNR);
    saveBitsetToFile(received_message, "received_message.txt");

    //deInterleaving
    bitset<2*(length+generator_size-1)>decoded_message1=deInterleaving(received_message,4);
    saveBitsetToFile(decoded_message1, "deinterleaved_message.txt");

    //convolution decoding
    bitset<(length+generator_size-1)>decoded_message2=viterbi_decode<(length+generator_size-1)>(decoded_message1);
    saveBitsetToFile(decoded_message2, "viterbi_decoded_message.txt");

    //CRC decoding
    bool is_valid = decodeCRC(decoded_message2, polynomial);
    return is_valid;

}




int main(){
    for(double SNR=1;SNR<=10;SNR++){
        int error_count=0;
        for(int i=0;i<500;i++){
            if(!experiment(SNR)){
                error_count++;
            }
        }
        cout<<"SNR="<<SNR<<" error rate: "<<error_count/500.0<<endl;
    }


    /*
    double SNR=4;
    cout<<"SNR="<<SNR<<" is valid: "<<experiment(SNR);*/
    return 0;
}