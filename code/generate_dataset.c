#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
  #include <direct.h>
  #define MKDIR(folder) _mkdir(folder)
#else
  #include <sys/stat.h>
  #define MKDIR(folder) mkdir(folder, 0755)
#endif

// Convert signed int (-16..15) to 5-bit two's complement binary string
void toBinary5(int n, char *binStr) {
    unsigned int val;
    if (n < 0)
        val = (1 << 5) + n;  // two’s complement
    else
        val = n;

    for (int i = 4; i >= 0; i--) {
        binStr[4 - i] = ((val >> i) & 1) + '0';
    }
    binStr[5] = '\0';
}

int main(void) {
    const char *dir = "dataset";
    const char *path = "../dataset/input_data.txt";

    // Create folder if not exists
    MKDIR(dir);

    FILE *fp = fopen(path, "w");
    if (fp == NULL) {
        perror("Error creating file");
        return 1;
    }

    int num_pairs = 20000;
    fprintf(fp, "%d\n", num_pairs);
    srand((unsigned)time(NULL));

    printf("Generating %d pairs of 5-bit binary numbers...\n", num_pairs);

    for (int i = 0; i < num_pairs; ++i) {
        int a, b;
        int choice = rand() % 2; // 0 → a negative, 1 → b negative

        if (choice == 0) {
            a = -(rand() % 16 + 1);  // -1 to -16
            b = rand() % 16;         // 0 to 15
        } else {
            a = rand() % 16;         // 0 to 15
            b = -(rand() % 16 + 1);  // -1 to -16
        }

        char binA[6], binB[6];
        toBinary5(a, binA);
        toBinary5(b, binB);

        fprintf(fp, "%s %s\n", binA, binB);

        if ((i + 1) % 5000 == 0) {
            printf("  Generated %d pairs...\n", i + 1);
            fflush(stdout);
        }
    }

    fclose(fp);
    printf("\n✓ Dataset successfully created!\n");
    printf("✓ File location: %s\n", path);
    printf("✓ Total pairs: %d\n", num_pairs);

    return 0;
}
