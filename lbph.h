#ifndef LBPH_H
#define LBPH_H

typedef struct {
    int w;
    int h;
    unsigned char *px;
} Image;

typedef struct {
    int label;
    int n;
    float *hist;
} Model;

void compute(const Image *img, int radius, int neighbors, int columns, int rows, float *hist);
int  train(Model *models, int faces, const Image *imgs, const int *IDs, int radius, int neighbors, int columns, int rows);
int  predict(const Model *models, int faces, const Image *probe, int radius, int neighbors, int columns, int rows, float *bestDist);

#endif
