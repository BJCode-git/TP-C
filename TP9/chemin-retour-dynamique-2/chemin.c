#include <stdio.h>
#include <stdlib.h>

//gauche (1), aller à droite (2), aller tout droit (3), monter (4) et descendre (5)

int give_back(int direction){
	switch (direction){
		case 1:
			return 2;
		case 2:
			return 1;
		case 3:
			return 3;
		case 4:
			return 5;
		case 5:
			return 4;
	}

	return 0;
}

void chemin_inverse(){
	int dir=0;
	scanf("%i",&dir);

	if(!feof(stdin))
		chemin_inverse();

	dir = give_back(dir);
	if (dir!=0)
	{
		printf("%i\n",dir);
	}
	return;
}


int main(void){
	chemin_inverse();
	return 0;
}