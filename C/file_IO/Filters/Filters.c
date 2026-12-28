// Filter 파일 입출력
// Filter size와 channel 입력 받기
// 

/*
1. 컴파일 할 때마다 랜덤으로 값 Write
2. 컴파일 할 때마다 같은 값으로 랜덤으로 값 Write

*/
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


int main(void)
{
	char filename[100];
	char filepath[256];

	int f_Width, f_Height;
	int size;
	int channel;
	int cnt_filter;

	const char* directory = "../../material/";

	// scanf로 filter size 입력(width, height, channel, cnt_filter)
	printf("Input Width & Height & channel & cnt_filter: ");
	scanf("%d %d %d %d", &f_Width, &f_Height, &channel, &cnt_filter);

	size = f_Width * f_Height;


	printf("File name: ");
	if (scanf("%99s", filename) != 1)
		return 1;

	snprintf(filepath, sizeof(filepath),
		"%s%s%d%d_%d%d.txt", directory, filename, f_Width, f_Height, channel, cnt_filter);

	FILE* fp = fopen(filepath, "w");

	if (fp == NULL) {
		perror("fopen");
		return 1;
	}

	printf("Opened file: %s\n", filepath);	


	

	srand((unsigned int)time(NULL));		// 실행될때마다 다른 난수 write
	// srand(42);								// 실행될때마다 동일한 난수 write

	for (int i = 0; i < size * channel * cnt_filter; i++)
	{
		fprintf(fp, "%d\n", rand()%256);		

	}

	fclose(fp);
	printf("Closed file: %s\n", filepath);
	
	return 0;
}