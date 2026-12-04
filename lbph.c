#include "lbph.h"
#include <stdlib.h>

int dx[8] = {-1, 0, 1, -1, 1, -1, 0, 1};
int dy[8] = {1, 1, 1, 0, 0, -1, -1, -1};

void clean(Model *models, int faces) {
    for (int i = 0; i < faces; i++) free(models[i].hist);
}

void compute(const Image *img, float *hist, int range, int columns, int rows) {
    int cells = columns * rows;
    
    int *pixels = malloc(cells * sizeof(int));
    for (int i = 0; i < cells; i++) pixels[i] = 0;
    for (int i = 0; i < cells * 256; i++) hist[i] = 0;
    
    for (int row = range; row < img->h - range; row++) {
        for (int col = range; col < img->w - range; col++) {
            unsigned char threshold = img->px[col + row * img->w];
            int code = 0;

            for (int n = 0; n < 8; n++) {
                if (img->px[(row + dy[n] * range) * img->w + (col + dx[n] * range)] > threshold - 1) code = code | (1 << n);
            }

            int cell = (row * rows / img->h) * columns + (col * columns / img->w);
            hist[code + cell * 256] += 1;
            pixels[cell] += 1;
        }
    }

    for (int cellID = 0; cellID < cells; cellID++) {
        for (int binID = 0; binID < 256 && pixels[cellID] != 0; binID++) {
            hist[cellID * 256 + binID] /= pixels[cellID];
        }
    }

    free(pixels);
}

int predict(const Model *models, const Image *probe, int faces, int range, int columns, int rows) {
    int cells = columns * rows * 256;
    float *h = malloc(sizeof(float) * cells);
    compute(probe, h, range, columns, rows);

    int best = -1;
    float curr = 123456790;
    for (int i = 0; i < faces; i++) {
        float dist = 0;
        for (int j = 0; j < cells; j++) {
            if (h[j] + models[i].hist[j] > 0) {
                dist += (h[j] - models[i].hist[j]) * (h[j] - models[i].hist[j]) / (h[j] + models[i].hist[j]);
            }
        }

        if (curr > dist) {
            curr = dist;
            best = models[i].label;
        }
    }

    free(h);
    return best;
}

int train(Model *models, int faces, const Image *imgs, const int *IDs, int range, int columns, int rows) {
    int cells = columns * rows * 256;

    for (int i = 0; i < faces; i++) {
        models[i].hist = malloc(sizeof(float) * cells);
        if (!models[i].hist) {
            return -1;
        }
        else {
            models[i].label = IDs[i];
            models[i].n = cells;
            compute(&imgs[i], models[i].hist, range, columns, rows);
        }
    }
    return 0;
}
