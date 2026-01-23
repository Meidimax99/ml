#include <stdio.h>
#include <stdlib.h>
#include "cbmp/cbmp.h"

int main(int argc, char **argv) {
    
    BMP* bmp = bopen(argv[1]);

    unsigned int x, y, width, height;
    unsigned char r, g, b;

    // Gets image width in pixels
    width = get_width(bmp);

    // Gets image height in pixels
    height = get_height(bmp);

    for (x = 0; x < width; x++)
    {
        for (y = 0; y < height; y++)
        {
            // Gets pixel rgb values at point (x, y)
            get_pixel_rgb(bmp, x, y, &r, &g, &b);

            unsigned int gray = r + g + b;
            gray = gray / 3;

            // Sets pixel rgb values at point (x, y)
            set_pixel_rgb(bmp, x, y, gray, gray, gray);
        }
    }

    // Write bmp contents to file
    bwrite(bmp, argv[2]);

    // Free memory
    bclose(bmp);
    return 0;
}
