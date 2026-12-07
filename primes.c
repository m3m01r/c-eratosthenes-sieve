// 	primes.c
// 	Řešení IJC-DU1, příklad a), 21.3.2024
// 	Autor: Tasmassys Danil, xtasmad00, FIT
// 	Přeloženo: gcc 11.4
// 	     


#include <stdio.h>
#include <time.h>
#include "eratosthenes.h"
#include "error.h"


int main()
{
	clock_t start = clock();
	bitset_t primes;
	bitset_alloc(&primes,666000000);
	Eratosthenes(primes);
	int count = 0;
	for(bitset_index_t index = primes[0]; index >= 1; index-- )
	{
		if(bitset_getbit(primes, index))
			count++;
		if(count == 10)
		{
			while(count>0)
			{
				if(bitset_getbit(primes, index))
				{
					printf("%lu\n", index);	
					count--;
				}
				index++;
			}
			break;
		}
	}
	bitset_free(primes);
	fprintf(stderr, "Time=%.3g\n", (double)(clock()-start)/CLOCKS_PER_SEC);
}	
