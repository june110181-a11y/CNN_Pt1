#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>


int main(void)
{

    int Width, Height, channels;

    const char* directory = "../../material/";

    const char* Input_Name = "Input_data";
    char Input_Path[256];

    printf("Enter Width & Height & channels: ");
    scanf("%d %d %d", &Width, &Height, &channels);

    int Input_size = Width * Height;

    snprintf(Input_Path, sizeof(Input_Path),
        "%s%s%d%d_%d.txt", directory, Input_Name, Width, Height, channels);

    FILE* fp = fopen(Input_Path, "w");

    if (fp == NULL) {
        printf("File open failed\n");
        return 1;
    }

    for (int i = 1; i <= Input_size* channels; i++) {
        fprintf(fp, "%d\n", i);
    }

    printf("Complete write Input Data in %s\n", Input_Path);

    fclose(fp);


	return 0;
}