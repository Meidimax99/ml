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
    
    unsigned int px, first, new_value, prev;
    int diff, compressed, undershoot;

    get_pixel_rgb(bmp, 0, 0, &r, &g, &b);

    first = (r + g + b) / 3;
    prev = first;
    for (y = 0; y < height; y++)
    {
        for (x = 0; x < width; x++)
        {
            // Gets pixel rgb values at point (x, y)
            get_pixel_rgb(bmp, x, y, &r, &g, &b);

            px = (r + g + b) / 3;
            
            diff = new_value - prev;

            // TODO Compression operation here
            compressed = diff;
            
            undershoot = diff - compressed; 

            new_value = px + compressed;
            // Sets pixel rgb values at point (x, y)
            set_pixel_rgb(bmp, x, y, new_value, new_value, new_value);
            prev = new_value;
        }
    }

    // Write bmp contents to file
    bwrite(bmp, argv[2]);

    // Free memory
    bclose(bmp);
    return 0;
}
