
#include <stdio.h>

int main() {
    int pages[100], frames[20];
    int n, f, i, j, k;
    int faults = 0, hit, farthest, replace, next;

    printf("Enter number of pages: ");
    scanf("%d", &n);

    if (n <= 0 || n > 100) {
        printf("Invalid number of pages.\n");
        return 1;
    }

    printf("Enter the page reference string:\n");
    for (i = 0; i < n; i++) {
        scanf("%d", &pages[i]);
    }

    printf("Enter number of frames: ");
    scanf("%d", &f);

    if (f <= 0 || f > 20) {
        printf("Invalid number of frames.\n");
        return 1;
    }

    for (i = 0; i < f; i++) {
        frames[i] = -1;
    }

    printf("\nPage\tFrames\t\tStatus\n");

    for (i = 0; i < n; i++) {
        hit = 0;

        for (j = 0; j < f; j++) {
            if (frames[j] == pages[i]) {
                hit = 1;
                break;
            }
        }

        if (hit == 0) {
            replace = -1;
            farthest = -1;

            for (j = 0; j < f; j++) {
                if (frames[j] == -1) {
                    replace = j;
                    break;
                }

                next = n;

                for (k = i + 1; k < n; k++) {
                    if (pages[k] == frames[j]) {
                        next = k;
                        break;
                    }
                }

                if (next > farthest) {
                    farthest = next;
                    replace = j;
                }
            }

            frames[replace] = pages[i];
            faults++;
        }

        printf("%d\t", pages[i]);

        for (j = 0; j < f; j++) {
            if (frames[j] == -1) {
                printf("- ");
            } else {
                printf("%d ", frames[j]);
            }
        }

        if (hit == 1) {
            printf("\tHit\n");
        } else {
            printf("\tPage Fault\n");
        }
    }

    printf("\nTotal Page Faults = %d\n", faults);
    printf("Total Page Hits = %d\n", n - faults);

    return 0;
}
