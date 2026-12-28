#include <stdio.h>

#define Input_size 784
#define Channels   1

int main(void)
{
    FILE* fp = fopen("../../material/Input_data.txt", "w");

    if (fp == NULL) {
        printf("File open failed\n");
        return 1;
    }

    for (int i = 1; i <= Input_size* Channels; i++) {
        fprintf(fp, "%d\n", i);
    }

    fclose(fp);


	return 0;
}