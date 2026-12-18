// tests lbph on the orl faces: 40 people, 10 photos each
// build: gcc -O2 -o test test.c lbph.c -lm
// run:   ./test att_faces

#include <stdio.h>
#include <time.h>
#include "lbph.h"

#define W 92    // photo width
#define H 112   // photo height
#define N 400   // number of photos

unsigned char pixels[N][W * H];
Image photos[N];
int person[N];  // which person is in each photo

// load one pgm photo into slot i
int load(char *path, int i) {
    FILE *f = fopen(path, "rb");
    if (f == NULL) return 0;

    int w, h, max;
    int ok = fscanf(f, "P5 %d %d %d", &w, &h, &max) == 3;  // header
    fgetc(f);                                                // skip one space
    ok = ok && fread(pixels[i], 1, W * H, f) == W * H;       // pixels
    fclose(f);

    photos[i].w = W;
    photos[i].h = H;
    photos[i].px = pixels[i];
    return ok;
}

// train on photos where use[i] is 1, test on the rest
// returns how many were guessed right
int run(int use[]) {
    Image train_photos[N];
    int train_person[N];
    Model models[N];
    int count = 0;

    for (int i = 0; i < N; i++) {
        if (use[i]) {
            train_photos[count] = photos[i];
            train_person[count] = person[i];
            count++;
        }
    }

    train(models, count, train_photos, train_person, 1, 8, 8);

    int right = 0;
    for (int i = 0; i < N; i++) {
        if (!use[i] && predict(models, &photos[i], count, 1, 8, 8) == person[i]) {
            right++;
        }
    }

    clean(models, count);
    return right;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("usage: ./test att_faces\n");
        return 1;
    }

    // photo i is person i/10+1, shot i%10+1
    for (int i = 0; i < N; i++) {
        char path[300];
        sprintf(path, "%s/s%d/%d.pgm", argv[1], i / 10 + 1, i % 10 + 1);
        if (!load(path, i)) {
            printf("cant read %s\n", path);
            return 1;
        }
        person[i] = i / 10 + 1;
    }

    int use[N];

    // test 1: train on shots 1-5, test on 6-10
    clock_t start = clock();
    for (int i = 0; i < N; i++) use[i] = (i % 10 < 5);
    int right = run(use);
    printf("split test: %d/200 = %.1f%% in %.2f s\n", right, right / 2.0, (double)(clock() - start) / CLOCKS_PER_SEC);
    
    // test 2: 10 rounds, each round leaves out a different shot of every person
    int total = 0;
    start = clock();
    for (int round = 0; round < 10; round++) {
        for (int i = 0; i < N; i++) use[i] = (i % 10 != round);
        total += run(use);
    }
    printf("cross validation: %d/400 = %.1f%% in %.2f s\n", total, total / 4.0, (double)(clock() - start) / CLOCKS_PER_SEC);
    
    printf("random guessing: 2.5%%\n");
    return 0;
}
