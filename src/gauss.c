#include <math.h>
#include "gauss.h"
#include <math.h>

/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */
int eliminate(Matrix *mat, Matrix *b){
	for(int i = 0; i < ((mat->r)-1);i++){
		int max_elem=i;
		for(int k = i+1; k < mat->r;k++){
			if(fabs(mat->data[k][i])>fabs(mat->data[max_elem][i])){
				max_elem=k;
			}
		}
		if(max_elem!=i){
			for(int m = 0; m < mat->c;m++){
				double temp=mat->data[i][m];
				mat->data[i][m]=mat->data[max_elem][m];
				mat->data[max_elem][m]=temp;
			}
			double temp=b->data[max_elem][0];
			b->data[max_elem][0]=b->data[i][0];
			b->data[i][0]=temp;
		}
		if(mat->data[i][i]==0){
			return 1;
		}
		for(int j = i+1; j < mat->r;j++){
			double ilerazy=mat->data[j][i]/mat->data[i][i];
			for(int k = i; k < mat->r;k++){
				mat->data[j][k]-=ilerazy*mat->data[i][k];
			}
			b->data[j][0]-=ilerazy*b->data[i][0];
		}
	}
	if (mat->data[mat->r-1][mat->r-1] == 0){
		return 1;
	}
	return 0;
}