// 	bitset.h
// 	Řešení IJC-DU1, příklad a), 21.3.2024
// 	Autor: Tasmassys Danil, xtasmad00, FIT
// 	Přeloženo: gcc 11.4
// 	     
//

#ifndef BITSET_T
#define BITSET_T

#include <stdio.h>
#include <stdlib.h>
#include "error.h"
#include <limits.h>
#include <assert.h>

typedef unsigned long *  bitset_t;

typedef unsigned long bitset_index_t;

#define bitset_create(jpole,velikost) \
    	_Static_assert((velikost) > 0, "Size must be greater than 0"); \
 	unsigned long jpole[((velikost + 1) / CHAR_BIT) + 1 + !!((velikost + 1) % CHAR_BIT)] = {velikost}

#ifdef USE_INLINE

	static inline void bitset_free(bitset_t jpole)
	{
		free(jpole);
	}

	static inline void bitset_alloc(bitset_t *jpole,long velikost)
	{
		assert(velikost > 0);
		if (!((*jpole) = (unsigned long *)malloc(((velikost + 1) / CHAR_BIT + 1 + !!((velikost + 1)%(CHAR_BIT)))*sizeof(unsigned long))))
		{
		       	error_exit("bitset_alloc: Chyba alokace pameti\n");
	               	fprintf(stderr, "bitset_alloc: Chyba alokace paměti\n");
                    	exit(EXIT_FAILURE);
		}
		else
		{
			*jpole[0] = velikost;		
		}
	}

	static inline unsigned long bitset_size(bitset_t jpole)
	{
		return jpole[0];
	}

	static inline void bitset_fill(bitset_t jpole,int bolvyr)
	{
		unsigned long correctsize = ((jpole[0] + CHAR_BIT - 1) / CHAR_BIT);
		for (unsigned long i = 1; i <= correctsize;i++)
			{
				if(bolvyr)
				{		
					jpole[i] = ULONG_MAX;
				}	
				else
				{	
					jpole[i] = 0;
				}	
			}
	}

	static inline void bitset_setbit(bitset_t jpole,bitset_index_t index,int bolvyr)
	{
		if(index > jpole[0])
		{
			error_exit("bitset_setbit: Index %lu mimo rozsah 0..%lu", (unsigned long)index, (unsigned long)jpole[0]);
		}
		if(bolvyr)
		{
			jpole[(index / CHAR_BIT) + 1] |= (1UL << (index % CHAR_BIT ));
		}
		else
		{
			jpole[(index / CHAR_BIT) + 1] &= ~(1UL << (index % CHAR_BIT ));
		} 
	
	}

	static inline unsigned long bitset_getbit(bitset_t jpole,bitset_index_t index)
	{
		if(index > jpole[0])
		{
			error_exit("bitset_getbit: Index %lu mimo rozsah 0..%lu\n", (unsigned long)index, (unsigned long)jpole[0]);
		}
		unsigned long cislo =  jpole[(index / CHAR_BIT) + 1];
		unsigned long indexcis = index % CHAR_BIT;
		return (cislo >> indexcis) & 1;
	}
#endif
#ifndef USE_INLINE
	#define bitset_free(jpole) (free(jpole))

	#define bitset_alloc(jpole,velikost)\
	do { \
		assert(velikost > 0);\
		if (!((*jpole) = (unsigned long *)malloc(((velikost + 1) / CHAR_BIT + 1 + !!((velikost + 1) % (CHAR_BIT))) * sizeof(unsigned long)))) { \
		    fprintf(stderr, "bitset_alloc: Chyba alokace paměti\n"); \
		    exit(EXIT_FAILURE); \
		} \
		*jpole[0] = velikost;\
	} while (0)

	#define bitset_size(jpole) (jpole[0]) 
	
	#define bitset_fill(jpole,bolvyr)\
	do {\
		unsigned long correctsize = ((jpole[0] + CHAR_BIT - 1) / CHAR_BIT);\
		for (unsigned long i = 1; i <= correctsize;i++)\
			{\
				if(bolvyr)\
				{\
					jpole[i] = ULONG_MAX;\
				}\
				else\
				{\
					jpole[i] = 0;\
				}\
			}\
	} while (0)

	#define bitset_setbit(jpole,index,bolvyr)\
       	((index > jpole[0]) ? error_exit("bitset_getbit: Index %lu mimo rozsah 0..%lu\n", (unsigned long)index, (unsigned long)jpole[0]), 2:\
       	((bolvyr)?  (jpole[(index / CHAR_BIT) + 1] |= (1UL << (index % CHAR_BIT ))) :\
	            (jpole[(index / CHAR_BIT) + 1] &= ~(1UL << (index % CHAR_BIT )))))
	
	#define bitset_getbit(jpole,index)\
       	((index > jpole[0]) ? error_exit("bitset_getbit: Index %lu mimo rozsah 0..%lu", (unsigned long)index, (unsigned long)jpole[0]), 2:\
		  	     ((jpole[(index / CHAR_BIT) + 1] >> ((index) % CHAR_BIT)))&1)
#endif

#endif 
