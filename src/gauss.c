#include "gauss.h"
#include <math.h>

/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */
int eliminate(Matrix *mat, Matrix *b){
    int pivot;
    double tmp;
    for(int i = 0; i < ((mat->r)-1);i++){
		    // Szukanie Pivota
        pivot = i;
        for(int l = i+1; l < mat->r; l++) {
            if (fabs(mat->data[l][i]) > fabs(mat->data[pivot][i]))
            	pivot = l;
        }   
            // Zamiana wierszy
		if (pivot != i) {
			for(int m = 0; m < mat->c; m++){
				tmp = mat->data[pivot][m];
				mat->data[pivot][m] = mat->data[i][m];
				mat->data[i][m] = tmp;
			}     
			tmp = b->data[pivot][0];
        	b->data[pivot][0] = b->data[i][0];
     		b->data[i][0] = tmp;  
		}
			// Jeśli w kolumnie są same zera
        if (mat->data[i][i]==0){
            return 1;
        }
			// Mnożenie
        for(int j = i+1; j < mat->r;j++){
            double ilerazy=mat->data[j][i]/mat->data[i][i];
            for(int k = i; k < mat->c;k++){
                mat->data[j][k]-=ilerazy*mat->data[i][k];
            }
            b->data[j][0]-=ilerazy*b->data[i][0];
        }
    }
		// Jeśli ostatni wiersz ma same zera
	if (mat->data[mat->r - 1][mat->r - 1] == 0)
		return 1;
    return 0;
}