#include "source.h"

int SommeDesCarres(int n)
{
	int i,somme=0;
	
	for (i=0;i<=n;i++)
	somme+=i*i;
	
	return(somme);
}
