// 	eratosthenes.c
// 	Řešení IJC-DU1, příklad a), 21.3.2024
// 	Autor: Tasmassys Danil, xtasmad00, FIT
// 	Přeloženo: gcc 11.4
// 	     


#include <stdio.h>
#include "bitset.h"
#include "error.h"
#include "eratosthenes.h"
#include <math.h>





void Eratosthenes(bitset_t pole)
{
 	bitset_fill(pole, 1);
	unsigned long kvadrat = sqrt(pole[0]);
	for (bitset_index_t i = 2; i <= kvadrat; i++)
		{
			if(bitset_getbit(pole, i))
				{
					for (unsigned long j = i + i; j <= pole[0]; j += i)
						bitset_setbit(pole,j,0);
				}
		}
}


