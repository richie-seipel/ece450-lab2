#define N 16
#include "ap_int.h"

//only need 4 bits for the coefficients
typedef ap_int<4> coef_t;
//adder output is 9 bits
typedef ap_int<9> data_t;
//largest signed 9 bit num * 4 bit num is 11 bits + 1 for sign
typedef ap_int<12> acc_t;

void my_fir(acc_t *y, data_t x){

	//no handshake signal for x
	#pragma HLS INTERFACE ap_none port=x
	//no handshake signal for y
	#pragma HLS INTERFACE ap_none port=y
	//don't generate control logic for starting/stopping the function
	//can't run C/RTL co-simulation with this
	#pragma HLS INTERFACE ap_ctrl_none port=return

	coef_t c[N] = {
			1, 2, 0, -3, 0, 4, -5, 0, 1, -2, 0, -3, 0, 4, -5, 0
	};
	static data_t shift_reg[N];
	acc_t acc;
	//N is 16 so i = 16 - 1 = 15, 4 bit unsigned range is 0 to 15
	ap_uint<4> i;

	acc = 0;

	SHIFT_LOOP: for(i = N - 1; i > 0; i--){
		#pragma HLS UNROLL factor = 5
		shift_reg[i] = shift_reg[i - 1];
	}

	shift_reg[0] = x;

	ACC_LOOP: for(i = N - 1; i >= 0; i--){
		#pragma HLS UNROLL factor = 5
		acc += shift_reg[i] * c[i];
	}

	*y = acc;
}
