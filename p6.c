#include <stdio.h>
#include <string.h>
#define MAX 200
// XOR the remainder with generator (excluding the first bit)
void xor_op(char rem[], char gen[]) {
    for (int i = 1; i < strlen(gen); i++)
        rem[i] = (rem[i] == gen[i]) ? '0' : '1';
}
// CRC division
void compute_crc(char data[], char gen[], char rem[]) {
    int n = strlen(gen);
    char temp[MAX];
    strcpy(temp, data);
    // Copy first n bits
    for (int i = 0; i < n; i++)
        rem[i] = temp[i];
    int idx = n;
    // Long division
    do {
        if (rem[0] == '1')
            xor_op(rem, gen);
        // Shift left
        for (int i = 0; i < n - 1; i++)
            rem[i] = rem[i + 1];
        rem[n - 1] = temp[idx++];
    } while (idx <= strlen(data));
}
int main() {
    char data[MAX], gen[MAX], rem[MAX];
    printf("Enter data: ");
    scanf("%s", data);
    printf("Enter generator: ");
    scanf("%s", gen);
    int n = strlen(gen);
    // Append n−1 zeros to data
    int original_len = strlen(data);
    for (int i = 0; i < n - 1; i++)
        strcat(data, "0");
    printf("Data + zeros: %s\n", data);
    // Compute checksum
    compute_crc(data, gen, rem);
    printf("Checksum: %s\n", rem);
    // Form codeword by appending remainder at the end
    for (int i = 0; i < n - 1; i++)
        data[original_len + i] = rem[i];
    printf("Codeword: %s\n", data);
    // -------- ERROR INJECTION --------
    int choice, pos;
    printf("Inject error? (1=yes, 0=no): ");
    scanf("%d", &choice);
    if (choice == 1) {
        printf("Enter bit position to flip (0-based index): ");
        scanf("%d", &pos);
        data[pos] = (data[pos] == '0') ? '1' : '0';
        printf("Erroneous Codeword: %s\n", data);
    }
    // -------- ERROR DETECTION --------
    compute_crc(data, gen, rem);  // recompute CRC
    int error = 0;
    for (int i = 0; i < n - 1; i++)
        if (rem[i] == '1')
            error = 1;
    if (error)
        printf("Error detected!\n");
    else
        printf("No error detected.\n");

    return 0;
}
