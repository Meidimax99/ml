#include <stdio.h>
#include <stdlib.h>
#include "cbmp/cbmp.h"
#include <math.h>

int clamp(int value, unsigned int exp) {
    int magnitude = exp2(exp);
    int min = -1 * magnitude / 2;
    int max = magnitude / 2 - 1;

    if(value > max) {
        return max;
    } else if(value < min) {
        return min;
    }
    return value;
}

int main(int argc, char **argv) {
    
    BMP* bmp = bopen(argv[1]);

    unsigned int compr = atoi(argv[3]);

    unsigned int x, y, width, height;
    unsigned char r, g, b;

    width = get_width(bmp);
    height = get_height(bmp);

 //   BMP** output = malloc(sizeof(bmp * 8));
 //   for(int i = 0; i < 8; i++) {
 //       output[i] = malloc(sizeof(BMP));
 //   }

    int px, first, new_value, prev;
    int diff, compressed, miss;

    miss = 0;

    get_pixel_rgb(bmp, 0, 0, &r, &g, &b);

    first = (r + g + b) / 3;
    prev = first;

    printf("Pos\tpx\tdif\tout\terr\tunder\n");
    for (y = 0; y < height; y++)
    {
        for (x = 0; x < width; x++)
        {
            // Encoding
            // Gets pixel rgb values at point (x, y)
            get_pixel_rgb(bmp, x, y, &r, &g, &b);

            px = (r + g + b) / 3;
            
            diff = px - prev;

            // TODO Compression operation here
            

            int adjusted_diff = diff + miss;
            compressed = clamp(adjusted_diff, compr);

            miss = adjusted_diff - compressed; 

            // Decoding
            // The only thing the decoder has available is:
            // - Decoded value of the previous pixel
            // - The new diff value the it has gotten
            new_value = prev + compressed;
            // Sets pixel rgb values at point (x, y)
            set_pixel_rgb(bmp, x, y, new_value, new_value, new_value);
            
//            if( x == 200) {
//                set_pixel_rgb(bmp, x, y, 0, 0, 0);
//            } else {
//                set_pixel_rgb(bmp, x, y, 255, 255, 255);
//            }
//
            printf("%d\t%d\t%d\t%d\t%d\t%d\n",y*height+x,px,diff,new_value,new_value-px,miss);
            prev = new_value;
        }
    }

    // Write bmp contents to file
    bwrite(bmp, argv[2]);

    // Free memory
    bclose(bmp);
    return 0;
}
