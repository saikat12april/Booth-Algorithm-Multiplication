#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
    #include <direct.h>
    #define MKDIR(folder) _mkdir(folder)
#else
    #include <sys/stat.h>
    #define MKDIR(folder) mkdir(folder, 0755)
#endif

// Convert 5-bit two’s complement binary string → integer
int binaryToInt5(const char *bin) {
    int value = 0;
    for (int i = 0; i < 5; i++) {
        value = (value << 1) | (bin[i] - '0');
    }
    // Adjust for negative (two's complement)
    if (bin[0] == '1')
        value -= 32; // 2^5 = 32
    return value;
}

// Convert integer → 10-bit two’s complement binary string
void intToBinary10(int n, char *bin) {
    unsigned int val = (n < 0) ? (1024 + n) : n; // 2^10 = 1024
    for (int i = 9; i >= 0; i--) {
        bin[9 - i] = ((val >> i) & 1) + '0';
    }
    bin[10] = '\0';
}

// Sequential Booth’s multiplication for 5-bit operands
int boothMultiply(int multiplicand, int multiplier) {
    int A = multiplicand; // Multiplicand
    int Q = multiplier;   // Multiplier
    int Q_1 = 0;          // Q-1
    int count = 5;        // Bit-width
    int ACC = 0;          // Accumulator

    while (count > 0) {
        int Q0 = Q & 1;
        if (Q0 == 1 && Q_1 == 0)
            ACC -= A;
        else if (Q0 == 0 && Q_1 == 1)
            ACC += A;

        // Arithmetic right shift on (ACC, Q, Q_1)
        int combined = (ACC << 6) | ((Q & 0x1F) << 1) | (Q_1 & 1);
        combined >>= 1;

        ACC = (combined >> 6);
        Q   = (combined >> 1) & 0x1F;
        Q_1 = combined & 1;

        // Sign extension for ACC
        if (ACC & (1 << 4)) ACC |= ~((1 << 5) - 1);

        count--;
    }

    return (ACC << 5) | (Q & 0x1F); // 10-bit result
}

int main(void) {
    // Create results directory if missing
    MKDIR("../results");

    FILE *in = fopen("../dataset/input_data.txt", "r");
    if (!in) {
        perror("Error opening input dataset");
        return 1;
    }

    FILE *out = fopen("../results/sequential_results.txt", "w");
    if (!out) {
        perror("Error creating output file");
        fclose(in);
        return 1;
    }

    int num_pairs;
    fscanf(in, "%d", &num_pairs);

    char multiplicand[6], multiplier[6], resultBin[11];
    int M, Q, product;

    // Start timing
    clock_t start = clock();

    // Process pairs and store in temporary file buffer
    FILE *temp = tmpfile();
    if (!temp) {
        perror("Error creating temporary buffer");
        fclose(in);
        fclose(out);
        return 1;
    }

    fprintf(temp, "%-5s %-15s %-15s %-15s\n", "No.", "Multiplicand", "Multiplier", "Result(10-bit)");
    fprintf(temp, "-------------------------------------------------------------\n");

    for (int i = 0; i < num_pairs; i++) {
        if (fscanf(in, "%s %s", multiplicand, multiplier) != 2) break;

        M = binaryToInt5(multiplicand);
        Q = binaryToInt5(multiplier);
        product = boothMultiply(M, Q);
        intToBinary10(product, resultBin);

        fprintf(temp, "%-5d %-15s %-15s %-15s\n", i + 1, multiplicand, multiplier, resultBin);
    }

    // End timing and compute metrics
    clock_t end = clock();
    double total_time = (double)(end - start) / CLOCKS_PER_SEC;
    double time_per_op = total_time / num_pairs;
    double ops_per_sec = (double)num_pairs / total_time;

    // Write performance metrics first
    fprintf(out, "=== BOOTH'S MULTIPLICATION - SEQUENTIAL VERSION ===\n\n");
    fprintf(out, "=== PERFORMANCE METRICS ===\n");
    fprintf(out, "Total Pairs Processed: %d\n", num_pairs);
    fprintf(out, "Total Execution Time: %.6f seconds\n", total_time);
    fprintf(out, "Time per Operation: %.9f seconds\n", time_per_op);
    fprintf(out, "Operations per Second: %.2f\n\n", ops_per_sec);

    // Copy table content from temp to output file
    rewind(temp);
    int ch;
    while ((ch = fgetc(temp)) != EOF) {
        fputc(ch, out);
    }

    fclose(temp);
    fclose(in);
    fclose(out);

    return 0;
}
