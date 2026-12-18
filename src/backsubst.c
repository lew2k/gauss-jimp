#include "backsubst.h"
/**
 * Zwraca 0 - wsteczne podstawienie zakonczone sukcesem
 * Zwraca 1 - błąd dzielenia przez 0 (element na diagonali = 0)
 * Zwraca 2 - błąd nieprawidłowych rozmiarów macierzy
 */
int  backsubst(Matrix *x, Matrix *mat, Matrix *b) {

	int r,c,row;
	double tmp;
	// Obsługa błędów
	if ( mat->c != mat->r || b->r != mat->r || b->c != 1 || x->r != mat->r || x->c != 1)
		return 2;

	for ( r = mat->r - 1 ; r >= 0 ; r--) {
		if ( mat->data[r][r] == 0 )
			return 1;
	}

	// Algorytm
	for ( r = mat->r - 1 ; r >= 0 ; r--) {
		c = mat->c - 1;
		row = mat->r - 1;
		tmp = b->data[r][0];
		while ( row > r ) { 
			tmp -= mat->data[r][c] * x->data[row][0];
			row--;
			c--;
		}
		x->data[r][0] = tmp / mat->data[r][c];
	}
	return 0;
}


