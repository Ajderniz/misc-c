
#include <stdio.h>
#include <stdlib.h>

#define V_LON 20
#define SLP 90000

#define RST "\x1b[0m"
#define AMR "\x1b[33m"

void graph(int v[], int swp1, int swp2)
{
	for (int i=0; i<V_LON; i++) {
		if (i == swp1 || i == swp2)
			printf(AMR);
		else
			printf(RST);
		printf("%d:\t",v[i]);
		for (int j=0; j<v[i]; j++)
			putchar('*');
		putchar('\n');
	}
	printf(RST);
}

int main(void)
{
	while (1) {
		int v[V_LON];
		for (int i=0; i<V_LON; i++)
			v[i] = rand() % V_LON;

		for (int gap=V_LON/2; gap>0; gap/=2) {
			for (int i=gap; i<V_LON; i++) {
				for (int j=i-gap; j>=0 && v[j]>v[j+gap]; j-=gap) {
					system("clear");
					graph(v,j,j+gap);
					getchar();

					int temp = v[j];
					v[j] = v[j+gap];
					v[j+gap] = temp;

					system("clear");
					graph(v,j,j+gap);

					getchar();
				}
			}
		}
	}
	return 0;
}
