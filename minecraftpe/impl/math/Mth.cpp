#include <math/Mth.hpp>
float Mth::_sin[65536];
//ida is so terrible at autodetecting const values when viewing them in disassembler
//pi is 3.1416 even though 0x40490FDB is 3.141593 according to my simple c script
//and 3.1416 is 0x40490ff9
//even if u change FPNUM_DIGITS and FPNUM_LENGTH to something else it doesnt increase
//precision: it just adds useless zeros
//you should use idc's get_float(addr) (or something similar) to get actual values
const float Mth::PI = 3.1415927410125732f;
const float Mth::TAU = 6.2831854820251465f;
const float Mth::DEGRAD = 0.01745329238474369f;
const float Mth::RADDEG = 57.2957763671875f;
//(ida completely removes decimal part from here)
//(the software costs >1k$/year btw <3)
const float Mth::_sinScale = 10430.3779296875f;
static Random _random;

float Mth::random(void){
	return _random.nextFloat();
}

uint32_t Mth::random(int32_t bound){
	return _random.genrand_int32() % bound;
}
