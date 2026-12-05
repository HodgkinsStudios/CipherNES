#include "../CipherNES_Ubuntu/nsf_wav.h"
#include <cassert>
#include <iterator>
#include <fstream>
#include <iostream>
int main(){NsfWavWriter w;assert(w.open("nsf_test.wav",44100));assert(w.append({-32768,0,32767}));assert(w.close());std::ifstream f("nsf_test.wav",std::ios::binary);std::vector<unsigned char>b((std::istreambuf_iterator<char>(f)),{});assert(b.size()==50);assert(b[4]==42&&b[40]==6&&b[44]==0&&b[45]==128&&b[48]==255&&b[49]==127);std::cout<<"WAV header and signed PCM passed\n";}
