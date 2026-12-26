#include <stdio.h>
#include <stdlib.h>
int main(){
    int request[100], n, head, i;
    int total = 0, distance, current;
    printf("Enter number of disk requests: ");
    scanf("%d", &n);
    if(n <= 0 || n > 100){
        printf("Invalid number of requests.\n");
        return 1;
    }
    printf("Enter the request queue:\n");
    for(i = 0; i < n; i++)
        scanf("%d", &request[i]);
    printf("Enter initial head position: ");

    scanf("%d", &head);
    current = head;
    printf("\nSeek Sequence: %d", head);
    for(i = 0; i < n; i++){
        distance = abs(request[i] - current);
        total += distance;
        current = request[i];
        printf(" -> %d", current);
    }
    printf("\nTotal Head Movement = %d cylinders\n", total);
    return 0;
}