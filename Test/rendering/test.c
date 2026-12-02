#include<stdio.h>
#include<stdlib.h>
#include<math.h>

int main()
{
a:
	float value = 0;
	printf("Enter a value:");
	scanf("%f",&value);
	printf("Sin of %f is %lf\n",value,sin(value)); 
	goto a;
}
