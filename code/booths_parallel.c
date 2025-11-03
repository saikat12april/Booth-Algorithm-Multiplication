#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>

#define MAX_PAIRS 50000
#define BIT_WIDTH 5

typedef struct {
    char multiplicand[6];
    char multiplier[6];
    char result[11];
} BoothPair;

// ----------------- Binary to Integer (5-bit Two's Complement) -----------------
int binaryToInt5(const char *bin) {
    int val = 0;
    for (int i = 0; i < BIT_WIDTH; i++) {
        val = (val << 1) | (bin[i] - '0');
    }
    if (bin[0] == '1') val -= (1 << BIT_WIDTH);
    return val;
}

// ----------------- Integer to Binary (10-bit Two's Complement) -----------------
void intToBinary10(int n, char *bin) {
    unsigned int val = (n < 0) ? (1024 + n) : n; // 2^10 = 1024
    for (int i = 9; i >= 0; i--)
        bin[9 - i] = ((val >> i) & 1) + '0';
    bin[10] = '\0';
}

// ----------------- Booth’s Multiplication (5-bit operands) -----------------
int boothMultiply(int multiplicand, int multiplier) {
    int A = multiplicand;
    int Q = multiplier;
    int Q_1 = 0;
    int ACC = 0;
    int count = BIT_WIDTH;

    while (count > 0) {
        int Q0 = Q & 1;
        if (Q0 == 1 && Q_1 == 0)
            ACC -= A;
        else if (Q0 == 0 && Q_1 == 1)
            ACC += A;

        // Combine ACC, Q, Q-1
        int combined = (ACC << (BIT_WIDTH + 1)) | ((Q & 0x1F) << 1) | (Q_1 & 1);
        combined >>= 1;

        ACC = combined >> (BIT_WIDTH + 1);
        Q = (combined >> 1) & 0x1F;
        Q_1 = combined & 1;

        if (ACC & (1 << 4)) ACC |= ~((1 << 5) - 1);
        count--;
    }

    return (ACC << 5) | (Q & 0x1F);
}

// ----------------- Read dataset from file -----------------
int read_dataset(const char *filename, BoothPair *pairs) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Error: Cannot open dataset file '%s'\n", filename);
        return 0;
    }

    int num_pairs;
    fscanf(fp, "%d", &num_pairs);

    for (int i = 0; i < num_pairs; i++) {
        fscanf(fp, "%s %s", pairs[i].multiplicand, pairs[i].multiplier);
    }

    fclose(fp);
    return num_pairs;
}

// ----------------- Save parallel results in binary format -----------------
void save_parallel_results(const char *filename, BoothPair *pairs,
                           int num_pairs, double exec_time, int num_threads) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf("Error: Cannot create output file '%s'\n", filename);
        return;
    }

    fprintf(fp, "=== BOOTH'S MULTIPLICATION - PARALLEL VERSION (OpenMP) ===\n\n");
    fprintf(fp, "=== PERFORMANCE METRICS ===\n");
    fprintf(fp, "Total Pairs Processed: %d\n", num_pairs);
    fprintf(fp, "Number of Threads: %d\n", num_threads);
    fprintf(fp, "Total Execution Time: %.6f seconds\n", exec_time);
    fprintf(fp, "Time per Operation: %.9f seconds\n", exec_time / num_pairs);
    fprintf(fp, "Operations per Second: %.2f\n\n", num_pairs / exec_time);

    fprintf(fp, "%-5s %-15s %-15s %-15s\n", "No.", "Multiplicand", "Multiplier", "Result(10-bit)");
    fprintf(fp, "-------------------------------------------------------------\n");

    for (int i = 0; i < num_pairs; i++) {
        fprintf(fp, "%-5d %-15s %-15s %-15s\n",
                i + 1, pairs[i].multiplicand, pairs[i].multiplier, pairs[i].result);
    }

    fclose(fp);
}

// ----------------- Compare sequential and parallel metrics -----------------
void compare_metrics(const char *seq_file, const char *par_file, const char *out_file) {
    FILE *seq = fopen(seq_file, "r");
    FILE *par = fopen(par_file, "r");
    FILE *out = fopen(out_file, "w");

    if (!seq || !par || !out) {
        printf("Error: Missing files for comparison\n");
        if (seq) fclose(seq);
        if (par) fclose(par);
        if (out) fclose(out);
        return;
    }

    double seq_time = 0.0, par_time = 0.0;
    int seq_pairs = 0, par_pairs = 0;

    char line[256];
    while (fgets(line, sizeof(line), seq))
        if (sscanf(line, "Total Execution Time: %lf", &seq_time)) break;

    while (fgets(line, sizeof(line), par))
        if (sscanf(line, "Total Execution Time: %lf", &par_time)) break;

    fprintf(out, "=== COMPARISON RESULTS ===\n\n");
    fprintf(out, "Sequential Execution Time: %.6f seconds\n", seq_time);
    fprintf(out, "Parallel Execution Time:   %.6f seconds\n", par_time);
    fprintf(out, "Speedup: %.2fx\n", seq_time / par_time);
    fprintf(out, "Performance Gain: %.2f%%\n", ((seq_time / par_time) - 1) * 100.0);

    fclose(seq);
    fclose(par);
    fclose(out);
}

// ----------------- MAIN FUNCTION -----------------
int main() {
    BoothPair *pairs = (BoothPair *)malloc(MAX_PAIRS * sizeof(BoothPair));
    if (!pairs) {
        printf("Error: Memory allocation failed.\n");
        return 1;
    }

    int num_pairs = read_dataset("../dataset/input_data.txt", pairs);
    if (num_pairs == 0) {
        free(pairs);
        return 1;
    }

    int thread_counts[] = {2, 4, 8, 16};
    int num_configs = sizeof(thread_counts) / sizeof(thread_counts[0]);

    for (int t = 0; t < num_configs; t++) {
        int num_threads = thread_counts[t];
        omp_set_num_threads(num_threads);

        double start = omp_get_wtime();

        #pragma omp parallel for schedule(static)
        for (int i = 0; i < num_pairs; i++) {
            int M = binaryToInt5(pairs[i].multiplicand);
            int Q = binaryToInt5(pairs[i].multiplier);
            int product = boothMultiply(M, Q);
            intToBinary10(product, pairs[i].result);
        }

        double end = omp_get_wtime();
        double exec_time = end - start;

        char out_filename[256];
        sprintf(out_filename, "../results/parallel_results_%d_threads.txt", num_threads);
        save_parallel_results(out_filename, pairs, num_pairs, exec_time, num_threads);

        if (num_threads == 2)
            compare_metrics("../results/sequential_results.txt", out_filename, "../results/comparison.txt");
    }

    free(pairs);
    return 0;
}
