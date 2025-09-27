#define N 16
#include "ap_int.h"

typedef int coef_t;
typedef int data_t;
typedef int acc_t;

void my_fir(data_t *y, data_t x){

	coef_t c[N] = {
			1, 2, 0, -3, 0, 4, -5, 0, 1, -2, 0, -3, 0, 4, -5, 0
	};
	static data_t shift_reg[N];
	acc_t acc;
	int i;

	acc = 0;
	LOOP: for(i = N - 1; i >= 0; i--){
		if(i == 0){
			acc += x * c[0];
			shift_reg[0] = x;
		}
		else {
			shift_reg[i] = shift_reg[i - 1];
			acc += shift_reg[i] * c[i];
		}
	}
	*y = acc;
}
