// For more information on PPM (P3) format, see https://paulbourke.net/dataformats/ppm/.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct to represent an image
struct image
{
    unsigned char ***data; // 3D matrix of unsigned char representing the image (height x width x 3 for RGB)
    int width;             // Width of the image
    int height;            // Height of the image
};

// Typedef the struct image to Image
typedef struct image Image;

/**
 * Loads an image from a (RGB+P3) PPM file.
 *
 * @param filename The path to the PPM file.
 * @param image    A pointer to the Image structure where the loaded image will be stored.
 */
void load_image_ppm(const char *filename, Image *image)
{
    char line[100];
    int maximum_pixel_value;
    char magic_number[3];

    // Open the file for reading
    FILE *file = fopen(filename, "r");  

    // Print error message is the file was not opened
    if (file == NULL)
    {
        printf("ERROR, the program can't open the flie, check if it exist");
    }

    // * Read the magic number (it must be P3): print error message if the file format is invalid
    fgets(line, 100, file);
    sscanf(line, "%s", magic_number);

    if (strcmp(magic_number, "P3"))
    {
        printf("Invalid format %s for magic number", magic_number);
    }

    // * Read the width and height of the image
    fgets(line, 100, file);
    sscanf(line, "%d %d", &image->width, &image->height);

    // * Read the maximum pixel value (it must be 255): print error message if the file format is invalid
    fgets(line, 100, file);
    sscanf(line, "%d", &maximum_pixel_value);

    if (maximum_pixel_value != 255)
    {
        printf("The maximum pixel value must be 255.");
    }

    // Allocate memory for the image data
    int i, j, k, a, b;

    image->data = (unsigned char ***) malloc(sizeof(char **) * image->height);

    if (image->data == NULL)
        {
            exit(1);
        }

    for (i = 0; i < image->height; i++)
    {
        image->data[i] = (unsigned char **)malloc(sizeof(char *) * image->width);
        if (image->data[i] == NULL)
        {
            for (a=0; a<i; a++)
            {
                free(image->data[a]);
            }
            free(image->data);
            exit(1);
        }
    }

    for (i = 0; i < image->height; i++)
    {
        for (j=0; j < image->width; j++)
        {
            image->data[i][j] = (unsigned char *)malloc(sizeof(char)*3);
            if (image->data[i][j] == NULL)
            {
                for (a=0; a<i; a++)
                {
                    for(b=0; b<j; b++)
                    {
                        free(image->data[a][b]);
                    }
                    free(image->data[a]);
                }
                free(image->data);
                exit(1);
            }
        }
    }

    // Read the image data
    /* code */
    unsigned char word;
    for (i=0; i<image->height; i++)
    {
        for (j=0; j<image->width; j++)
        {
            for (k=0; k<3; k++)
            {
                fscanf(file, "%s", &word);
                image->data[i][j][k] = word;
            }
        }
    }

    // Close the file
    fclose(file);
}


/**
 * Writes the given image to a (RGB+P3) PPM file.
 *
 * @param filename The name of the PPM file to write.
 * @param image The image to write.
 */
void write_image_to_ppm(const char *filename, const Image *image)
{
    FILE *file = fopen(filename, "w");
    if (!file)
    {
        printf("Error opening file for writing: %s\n", filename);
        return;
    }

    // Write the PPM header
    fprintf(file, "P3\n");                                 // P3 is the magic number for PPM P3 format
    fprintf(file, "%d %d\n", image->width, image->height); // Write the width and height of the image
    fprintf(file, "255\n");                                // Write the maximum pixel value

    // Write the image data
    for (int i = 0; i < image->height; i++)
    {
        for (int j = 0; j < image->width; j++)
        {
            fprintf(file, "%d %d %d", image->data[i][j][0], image->data[i][j][1], image->data[i][j][2]);
            if (j < image->width - 1)
            {
                fprintf(file, " ");
            }
            else
            {
                fprintf(file, "\n");
            }
        }
    }

    // Close the file
    fclose(file);
}


int main()
{
    // Declare an image structure
    Image image;

    // Load the image from the file "input.ppm"
    load_image_ppm("input.ppm", &image);

    // Write the image to the file "output.ppm"
    write_image_to_ppm("output.ppm", &image);

    return 0;
}