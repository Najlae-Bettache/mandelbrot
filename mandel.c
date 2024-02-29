#include "ppm.h"
#include <complex.h>
#include <math.h>
#include <stdio.h>

/* Paramètres fractale */
#define TRSH  2.0
#define ITER  1024ull

/* Taille de l'image de sortie */
#define SIZEX 1500
#define SIZEY 1500

/* Mapping pixel -> plan complexe */
static inline double cx(int x) {
    /* -2 -> 1 sur l'axe réel */
    const double qx = 3.0 / (double)SIZEX;
    return -2.0 + x * qx;
}

static inline double cy(int y) {
    /* -1 -> 1 sur l'axe imaginaire */
    const double qy = 2.0 / (double)SIZEY;
    return -1.0 + y * qy;
}

/* Petite structure couleur RGB entière */
struct col {
    unsigned char r;
    unsigned char g;
    unsigned char b;
};

/* Palette simple en fonction d'une valeur normalisée [0..max] */
static struct col getcol(int val, int max) {
    if (val < 0)   val = 0;
    if (val > max) val = max;

    double q = (max > 0) ? (double)val / (double)max : 0.0;
    struct col c = {0, 0, 0};

    /* Dégradé 4 bandes (bleu -> cyan -> jaune -> rouge) */
    if (q < 0.25) {
        /* 0..0.25 : noir -> bleu */
        c.r = 0;
        c.g = 0;
        c.b = (unsigned char)(q * 4.0 * 255.0);
    } else if (q < 0.5) {
        /* 0.25..0.5 : bleu -> cyan */
        c.r = 0;
        c.g = (unsigned char)((q - 0.25) * 4.0 * 255.0);
        c.b = 255;
    } else if (q < 0.75) {
        /* 0.5..0.75 : cyan -> jaune (on monte le rouge, garde vert haut, baisse bleu) */
        c.r = (unsigned char)((q - 0.5) * 4.0 * 255.0);
        c.g = 255;
        c.b = (unsigned char)(255 - (q - 0.5) * 4.0 * 255.0);
    } else {
        /* 0.75..1 : jaune -> rouge */
        c.r = 255;
        c.g = (unsigned char)(255 - (q - 0.75) * 4.0 * 255.0);
        c.b = 0;
    }
    return c;
}

int main(void) {
    struct ppm_image im;
    if (ppm_image_init(&im, SIZEX, SIZEY) != 0) {
        fprintf(stderr, "Erreur: ppm_image_init\n");
        return 1;
    }

    const double trsh2  = TRSH * TRSH;                 /* seuil au carré */
    const int    colref = (int)log((double)ITER);      /* ref palette en log */

    for (int j = 0; j < SIZEY; ++j) {
        for (int i = 0; i < SIZEX; ++i) {
            /* Point complexe associé au pixel (i,j) */
            const double complex c = cx(i) + cy(j) * I;

            /* Itérations de Mandelbrot */
            double complex z = 0.0 + 0.0 * I;
            unsigned long long iter = 0;
            while (iter < ITER) {
                /* Test d'échappement avant le carré suivant (économie) */
                const double zr = creal(z), zi = cimag(z);
                if (zr*zr + zi*zi > trsh2) break;

                z = z*z + c;
                ++iter;
            }

            /* Couleur : on utilise log(iter) pour un rendu plus doux */
            struct col cc = getcol((int)log((double)iter), colref);
            ppm_image_setpixel(&im, i, j, cc.r, cc.g, cc.b);
        }
    }

    if (ppm_image_dump(&im, "m.ppm") != 0) {
        fprintf(stderr, "Erreur: écriture m.ppm\n");
        ppm_image_release(&im);
        return 2;
    }

    ppm_image_release(&im);
    return 0;
}

