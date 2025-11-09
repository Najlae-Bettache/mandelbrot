#include <stdio.h>
#include <complex.h>
#include <math.h>
#include "ppm.h"

#define TRSH 2.0
#define ITER 1024u
#define SIZEX 1500
#define SIZEY 1500

static inline double cx(int x) {
    const double qx = 3.0 / (double)(SIZEX - 1);
    return -2.0 + x * qx;
}
static inline double cy(int y) {
    const double qy = 2.0 / (double)(SIZEY - 1);
    return -1.0 + y * qy;
}

int main(void)
{
    struct ppm_image im;
    if (ppm_image_init(&im, SIZEX, SIZEY) != 0) {
        fprintf(stderr, "Erreur allocation image\n");
        return 1;
    }

    const double colref = 255.0 / log((double)ITER);
    const double trsh2 = TRSH * TRSH;

    for (int i = 0; i < SIZEX; i++) {
        for (int j = 0; j < SIZEY; j++) {
            unsigned int iter = 0;
            double complex c = cx(i) + cy(j) * I;
            double complex z = 0.0 + 0.0 * I;

            while (iter < ITER) {
                double zr = creal(z), zi = cimag(z);
                double mod2 = zr * zr + zi * zi;
                if (mod2 > trsh2) break;
                z = z*z + c;
                iter++;
            }

            unsigned char r, g, b;
            if (iter == ITER || iter == 0) {
                r = g = b = 0;
            } else {
                int grey = (int)lround(255.0 * log((double)iter) / log((double)ITER));
                if (grey < 0) grey = 0;
                if (grey > 255) grey = 255;
                r = g = b = (unsigned char)grey;
            }
            ppm_image_setpixel(&im, i, j, r, g, b);
        }
    }

    if (ppm_image_dump(&im, "m.ppm") != 0) {
        fprintf(stderr, "Erreur écriture m.ppm\n");
        ppm_image_release(&im);
        return 2;
    }

    ppm_image_release(&im);
    return 0;
}

