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

void clean(Model *models, int faces);
void compute(const Image *img, float *hist, int range, int columns, int rows);
int  predict(const Model *models, const Image *probe, int faces, int range, int columns, int rows);
int  train(Model *models, int faces, const Image *imgs, const int *IDs, int range, int columns, int rows);

#endif
