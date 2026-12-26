#include <stdio.h>
#define P 5
#define R 3
int main()
{
int allocation[P][R] = {
{0, 1, 0},
{2, 0, 0},
{3, 0, 2},
{2, 1, 1},
{0, 0, 2}
};
int max[P][R] = {
{7, 5, 3},
{3, 2, 2},
{9, 0, 2},
{2, 2, 2},
{4, 3, 3}
};
int available[R] = {3, 3, 2};
int need[P][R];
int finish[P] = {0};
int safe[P];
int work[R];
int i, j, count = 0, found;
for(i = 0; i < P; i++)
for(j = 0; j < R; j++)
need[i][j] = max[i][j] - allocation[i][j];
for(j = 0; j < R; j++)
work[j] = available[j];
while(count < P)
{
found = 0;
for(i = 0; i < P; i++)
{
if(finish[i] == 0)
{
int possible = 1;
for(j = 0; j < R; j++)
{
if(need[i][j] > work[j])
{
possible = 0;
break;
}
}
if(possible)
{
for(j = 0; j < R; j++)
work[j] += allocation[i][j];
safe[count++] = i;
finish[i] = 1;
found = 1;
}
}
}
if(!found)
break;
}
if(count == P)
{
printf("System is in a SAFE state.\n");
printf("Safe Sequence: ");
for(i = 0; i < P; i++)
printf("P%d ", safe[i]);
printf("\n");
}
else
{
printf("System is NOT in a safe state.\n");
}
return 0;
}