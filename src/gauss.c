#include "gauss.h"

/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */
int eliminate(Matrix *mat, Matrix *b){
	for(int i = 0; i < ((mat->r)-1);i++){
		for(int j = i+1; j < mat->r;j++){
			if(mat->data[j][i]!=0){
				if(mat->data[i][i]==0){
					return 1;
				}
				double ilerazy=mat->data[j][i]/mat->data[i][i];
				for(int k = i; k < mat->r;k++){
					mat->data[j][k]-=ilerazy*mat->data[i][k];
				}
				b->data[j][0]-=ilerazy*b->data[i][0];
			}
		}
	}
		return 0;
}