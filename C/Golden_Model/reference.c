// CNN reference 
// 파라미터화하여 CNN 구현하기

/*
현재 진행 상태:
- Input Read & Print 완료
- Padding Print까지 완료

다음에 할거: 
- Filter Write 및 입력		ok
- 코드 안정성 및 개선		진행중
- Convolution 연산
- Pooling

Read_Input_data 함수를 Read_data로 좀 flexible하게 만들어야 할 듯 ok
*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h> // malloc
#include <stdint.h>
#include <string.h>	//memset

// Pooling type 선언;
typedef enum {
	MAX_POOL = 0,
	AVG_POOL = 1
} PoolType;

// 필요한 파라미터 구조체로 지정;
typedef struct 
{
	// Input size
	int in_Width;
	int in_Height;
	int in_Channels;

	// kernel size
	int k_Width;
	int k_Height;
	// Filter 개수
	int cnt_Filter;

	// Padding & Stride 여부와 크기
	int Padding;
	int Stride;

	// Pooling 방식: max, aver
	int pool_size;
	PoolType pool_type;
	
	// before pooling size
	int pre_pool_Width;
	int pre_pool_Height;

	// Output size after pooling
	int out_Width;
	int out_Height;
	int out_Channels;

}Config;

typedef struct {
	int* Input_data;	
	int* Input_Padding;

	int* Weight1;
	int* Weight2;

	int* Output_data;

}Data_set;



int Config_init(Config* cfg)
{
	if (cfg == NULL || cfg->Stride <= 0) {
		return 1;
	}

	int w_num = (cfg->in_Width + 2 * cfg->Padding - cfg->k_Width);
	int h_num = (cfg->in_Height + 2 * cfg->Padding - cfg->k_Height);

	cfg->pre_pool_Width = (w_num >= 0) ? (w_num / cfg->Stride + 1) : 0;
	cfg->pre_pool_Height = (h_num >= 0) ? (h_num / cfg->Stride + 1) : 0;

	cfg->out_Width = cfg->pre_pool_Width / cfg->pool_size;
	cfg->out_Height = cfg->pre_pool_Height / cfg->pool_size;
	cfg->out_Channels = cfg->cnt_Filter;

	return 0;
}

int print_Config(Config *cfg)
{
	printf("===================== Config Value =======================\n");
	printf("Input W, H, C: %d, %d, %d\n", cfg->in_Width, cfg->in_Height, cfg->in_Channels);
	printf("Kernel W, H, F: %d, %d, %d\n", cfg->k_Width, cfg->k_Height, cfg->cnt_Filter);
	printf("Padding & Stride: %d, %d\n", cfg->Padding, cfg->Stride);
	printf("pool_size & pooling_type: %d ", cfg->pool_size);
	switch (cfg->pool_type)
	{
		case MAX_POOL: printf("Max_Pooling\n"); break;
		case AVG_POOL: printf("Avg_Pooling\n"); break;
	}

	printf("Pre_pool_Width & Pre_pool_Height: %d, %d\n", cfg->pre_pool_Width, cfg->pre_pool_Height);
	printf("Out_Width, Out_Height, Out_Channel: %d, %d, %d\n", cfg->out_Width, cfg->out_Height, cfg->out_Channels);
	printf("===============================================================\n");
	return 0;
}

int Read_Data(const char* path, int* Data, int size)
{
	

	FILE* fp = fopen(path, "r");
	if (fp == NULL){
		perror("fopen");
		printf("Can't Read file in %s", path);
		return 1;
	}
	else {
		for (int i = 0; i < size; i++) {
			if (fscanf(fp, "%d", &Data[i]) != 1) {
				printf("Read error: index %d\n", i);
				fclose(fp);
				return 2;
			}
		}
	}
	fclose(fp);
	return 0;
}

int print_matrix_data(int *data, int Width, int channels)
{
	int size = Width * Width;
	for (int k = 0; k < channels; k++)
	{
		printf("<Channel %d> \n\n", k + 1);
		for (int i = k*size+0; i < k * size + size; i++)
		{
			printf("%4d ", *(data + i));
			if (i % Width == Width - 1)
			{
				printf("\n");
			}
		}
	}
	return 0;
}

int Padding(int *raw_data, int Pad, int raw_Width, int channels, int* data_o)
{
	int new_Width = raw_Width + 2 * Pad;

	int in_size = raw_Width * raw_Width;
	int out_size = new_Width * new_Width;

	// memset을 사용하여 array 값 0으로 초기화
	memset(data_o, 0,
		channels * out_size * sizeof(*data_o));

	// 이미 0으로 초기화했으므로 raw_data값만 본래 위치에 집어넣기만 하면 됨.
	// zero-padding 조건을 할 필요가 없음.

	for (int k = 0; k < channels; k++)
	{
		for (int y = 0; y < raw_Width; y++)
		{
			for (int x = 0; x < raw_Width; x++)
			{
				int in_idx = k * in_size
					+ y * raw_Width
					+ x;

				int out_idx = k * out_size
					+ (y + Pad) * new_Width
					+ (x + Pad);

				data_o[out_idx] = raw_data[in_idx];
			}
		}
	}
	return 0;
}

// dynamic allocate free;
void Free_Data(Data_set* Data)
{
	free(Data->Input_data);
	free(Data->Input_Padding);

	free(Data->Weight1);
	free(Data->Weight2);

	free(Data->Output_data);

	*Data = (Data_set){ 0 };
}


int main(void)
{
	int status = 1;
	const char* directory = "../material/";

	const char* Input_Name = "Input_data";
	const char* filter1 = "filter1";
	const char* filter2 = "filter2";

	char Input_Path[256];
	char filter1_Path[256];
	char filter2_Path[256];

	Config conv1 = {
		.in_Width		= 7		,
		.in_Height		= 7		,
		.in_Channels	= 2		,

		.k_Width		= 3		,
		.k_Height		= 3		,
		.cnt_Filter		= 2		,

		.Padding		= 1		,
		.Stride			= 1		,

		.pool_size		= 2		,
		.pool_type		= MAX_POOL
	};

	// Data initailization NULL;
	Data_set Data = { 0 };
	
	if(Config_init(&conv1)!=0)
		return 1;
	if(print_Config(&conv1)!=0)
		return 1;

	snprintf(Input_Path, sizeof(Input_Path),
		"%s%s%d%d_%d.txt", directory, Input_Name, conv1.in_Width, conv1.in_Height, conv1.in_Channels);
	

	int In_size = conv1.in_Width * conv1.in_Height * conv1.in_Channels;
	
	int Pad_Width = conv1.in_Width + 2 * conv1.Padding;
	int Pad_size = Pad_Width * Pad_Width * conv1.in_Channels;

	// 동적 할당 및 Data read; 
	Data.Input_data = (int*)malloc(sizeof(int) * In_size);
	if (Data.Input_data == NULL) {
		printf("Can't allocate Input data\n");
		goto cleanup;		
	}

	Data.Input_Padding = (int*)malloc(sizeof(int) * Pad_size);
	if (Data.Input_Padding == NULL) {
		printf("Can't allocate Input_Padding\n");
		goto cleanup;
	}


	//Read_Input_data(Data.Input_data, In_size);
	if (Read_Data(Input_Path, Data.Input_data, In_size) != 0) {
		goto cleanup;		
	}
	
	if (print_matrix_data(Data.Input_data, conv1.in_Width, conv1.in_Channels) != 0)
		goto cleanup;
	
	
	// Padding Input 설정;
	if (Padding(Data.Input_data, conv1.Padding, conv1.in_Width, conv1.in_Channels, Data.Input_Padding) != 0)
		goto cleanup;
	if (print_matrix_data(Data.Input_Padding, Pad_Width, conv1.in_Channels) != 0)
		goto cleanup;

	//Free_Data(&Data);
	//return 0;

	status = 0;
	
cleanup :
	Free_Data(&Data);

	return status;
}