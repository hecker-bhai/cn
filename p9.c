#include <stdio.h>

int min(int a, int b) {
    return (a < b) ? a : b;
}
int main() {
    int bucketSize, outRate, seconds;
    int incoming[25];
    int bucket = 0, drop = 0;
    printf("Enter bucket size: ");
    scanf("%d", &bucketSize);
    printf("Enter output (leak) rate: ");
    scanf("%d", &outRate);
    printf("Enter number of seconds to simulate: ");
    scanf("%d", &seconds);
    for (int i = 0; i < seconds; i++) {
        printf("Packets arriving at second %d: ", i + 1);
        scanf("%d", &incoming[i]);
    }
    printf("\nSec | In | Sent | Left | Dropped\n");
    printf("----------------------------------------\n");
    // Main simulation for each second
    for (int t = 0; t < seconds; t++) {
        bucket += incoming[t];

        // Check for overflow
        if (bucket > bucketSize) {
            drop = bucket - bucketSize;
            bucket = bucketSize;
        }

        int sent = min(bucket, outRate);
        bucket -= sent;

        printf("%2d  | %2d | %4d | %4d | %4d\n",
               t + 1, incoming[t], sent, bucket, drop);

        drop = 0; // reset drop for next second
    }

    // Drain remaining packets after last second
    int t = seconds;
    while (bucket > 0) {
        int sent = min(bucket, outRate);
        bucket -= sent;

        printf("%2d  |  0 | %4d | %4d | %4d\n",
               ++t, sent, bucket, 0);
    }

    return 0;
}
