
#include <stdio.h>

int main() {
    int pages[100], frames[20], recent[20];
    int n, f, i, j;
    int faults = 0, hit, least;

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
        recent[i] = -1;
    }

    printf("\nPage\tFrames\t\tStatus\n");

    for (i = 0; i < n; i++) {
        hit = 0;

        for (j = 0; j < f; j++) {
            if (frames[j] == pages[i]) {
                hit = 1;
                recent[j] = i;
                break;
            }
        }

        if (hit == 0) {
            least = -1;

            for (j = 0; j < f; j++) {
                if (frames[j] == -1) {
                    least = j;
                    break;
                }

                if (least == -1 || recent[j] < recent[least]) {
                    least = j;
                }
            }

            frames[least] = pages[i];
            recent[least] = i;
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
