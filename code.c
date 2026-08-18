 #include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define INPUT_FILENAME         "image268x324"
#define REGION_OUTPUT_FILENAME "region_output.raw"
#define SUPERPIX_OUTPUT_FILENAME "superpixel_output.raw"

#define ROWS       324
#define COLUMNS    268
#define K_CLUSTERS 5            
#define ITERATIONS 10            
#define THRESHOLD  20            

unsigned char inputImage[ROWS][COLUMNS];
unsigned char regionOutput[ROWS][COLUMNS];
unsigned char superpixelOutput[ROWS][COLUMNS];

// REGION GROWING 
void region_grow(int xseed, int yseed, int threshold, unsigned char label) {
    int xvar[ROWS * COLUMNS];
    int yvar[ROWS * COLUMNS];
    int front = 0, rear = 0;

    int sum = inputImage[yseed][xseed];
    int rsize = 1;
    int rmean = sum;

    regionOutput[yseed][xseed] = label;
    xvar[rear] = xseed;
    yvar[rear] = yseed;
    rear++;

    int dx[4] = {1, -1, 0, 0};
    int dy[4] = {0, 0, 1, -1};

    while (front < rear) {
        int x = xvar[front];
        int y = yvar[front];
        front++;

        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];

            if (nx >= 0 && nx < COLUMNS && ny >= 0 && ny < ROWS && regionOutput[ny][nx] == 0) {
                int diff = abs(inputImage[ny][nx] - rmean);
                if (diff <= threshold) {
                    regionOutput[ny][nx] = label;
                    sum += inputImage[ny][nx];
                    rsize++;
                    rmean = sum / rsize;
                    xvar[rear] = nx;
                    yvar[rear] = ny;
                    rear++;
                }
            }
        }
    }
}

// K-MEANS SUPERPIXEL  
void kmeans_superpixels() {
    int cluster_center[K_CLUSTERS];
    int cluster_sum[K_CLUSTERS];
    int cluster_count[K_CLUSTERS];
    int labels[ROWS][COLUMNS];

    
    for (int k = 0; k < K_CLUSTERS; k++) {
        cluster_center[k] = (255 / K_CLUSTERS) * k + (255 / (2 * K_CLUSTERS));
    }

    for (int it = 0; it < ITERATIONS; it++) {
        
        for (int k = 0; k < K_CLUSTERS; k++) {
            cluster_sum[k] = 0;
            cluster_count[k] = 0;
        }

        
        for (int y = 0; y < ROWS; y++) {
            for (int x = 0; x < COLUMNS; x++) {
                int min_diff = 999;
                int best_k = 0;
                for (int k = 0; k < K_CLUSTERS; k++) {
                    int diff = abs(inputImage[y][x] - cluster_center[k]);
                    if (diff < min_diff) {
                        min_diff = diff;
                        best_k = k;
                    }
                }
                labels[y][x] = best_k;
                cluster_sum[best_k] += inputImage[y][x];
                cluster_count[best_k]++;
            }
        }

        
        for (int k = 0; k < K_CLUSTERS; k++) {
            if (cluster_count[k] > 0) {
                cluster_center[k] = cluster_sum[k] / cluster_count[k];
            }
        }
    }

    
for (int y = 0; y < ROWS; y++) {
    for (int x = 0; x < COLUMNS; x++) {
        int k = labels[y][x];
        superpixelOutput[y][x] = (unsigned char)(k * (255 / (K_CLUSTERS - 1))); 
    }
}
}

// MAIN 
int main(void) {
    FILE *inputFile, *outputFile;
    int i, j;

    // Load image
    inputFile = fopen(INPUT_FILENAME, "rb");
    if (!inputFile) {
        printf("Error: Cannot open input image.\n");
        return 1;
    }
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLUMNS; j++) {
            fread(&inputImage[i][j], 1, 1, inputFile);
        }
    }
    fclose(inputFile);


    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLUMNS; j++) {
            regionOutput[i][j] = 0;
            superpixelOutput[i][j] = 0;
        }
    }

    
    region_grow(0, 0, THRESHOLD, 255); 

    kmeans_superpixels();

    
    outputFile = fopen(REGION_OUTPUT_FILENAME, "wb");
    if (!outputFile) {
        printf("Error.\n");
        return 1;
    }
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLUMNS; j++) {
            fwrite(&regionOutput[i][j], 1, 1, outputFile);
        }
    }
    fclose(outputFile);

   
    outputFile = fopen(SUPERPIX_OUTPUT_FILENAME, "wb");
    if (!outputFile) {
        printf("Error: Cannot write superpixel output image.\n");
        return 1;
    }
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLUMNS; j++) {
            fwrite(&superpixelOutput[i][j], 1, 1, outputFile);
        }
    }
    fclose(outputFile);

    printf("Saved:\n - %s\n - %s\n", REGION_OUTPUT_FILENAME, SUPERPIX_OUTPUT_FILENAME);
    return 0;
}