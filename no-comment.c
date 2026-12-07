// 	no-comment.c
// 	Řešení IJC-DU1, příklad a), 21.3.2024
// 	Autor: Tasmassys Danil, xtasmad00, FIT
// 	Přeloženo: gcc 11.4
// 	     

#include <stdio.h>
#include <stdlib.h>
#include "error.h"


int main(int argc, char **argv)
{
	FILE *file;

    	if (argc > 1)
       	{
        	file = fopen(argv[1], "r");
        	if (!file) 
		{
            	printf("Could not open file");
            	return 1;
        	}
   	}
 	else 
	{
        	file = stdin;
    	}	

	int c;
   	int stav = 0;

 	

	while ((c = fgetc(file)) != EOF) 
	{
		switch (stav) 
		{
			case 0:
				if (c == '/') stav = 1;
				else if (c == '"') { stav = 4; putchar(c); }
				else if (c == '\'') { stav = 4; putchar(c); }
				else putchar(c);
				break;
			case 1:
				if (c == '*') stav = 2;
				else if (c == '/') { stav = 6; }
				else { stav = 0; putchar('/'); putchar(c); }
				break;
			case 2:
				if (c == '*') stav = 3;
				break;
			case 3:
				if (c == '/') { stav = 0; putchar(' '); }
				else if (c != '*') stav = 2;
				break;
			case 4:
				if (c == '\\') stav = 5;
				else if (c == '"') stav = 0;
				else if (c == '\'') stav = 0;
				putchar(c);
				break;
			case 5:
				stav = 4;
				putchar(c);
				break;
			case 6:
				if(c == '\\') stav = 7;
				else if (c == '\n'){ stav = 0; putchar(c);}
				break;
			case 7:
				if(c == '\n') stav = 6;
				else stav = 6;
				break;
		}
	}
	if(stav!=0)
	       error_exit("Error\n");
    	if (file != stdin) 
	{
    	    fclose(file);
    	}
	return 0;
}



