#include "disk.h"
#include <stdlib.h>
#include <string.h>
#include <fileapi.h>
#include <handleapi.h>
#include <errhandlingapi.h>

void _add_disk_region(
	lba64_t start,
	lba64_t end,
	void* data,
	uint64_t data_size,
	uint32_t* arr_n,
	disk_reg*** arr
){
	if (arr == 0) return;
	if (arr_n == 0) return;

	if (*arr == 0){
		if (*arr_n != 0) return;
		*arr = malloc(sizeof(disk_reg*));
	}else{
		*arr = realloc(*arr, (*arr_n + 1) * sizeof(disk_reg*));
	}

	disk_reg* reg = malloc(sizeof(disk_reg));
	reg->start = start;
	reg->end = end;
	reg->data = data;
	reg->data_size = data_size;

	(*arr)[*arr_n] = reg;
	(*arr_n)++;
}

int disk_save(
	char* 		dir,
	char* 		name,
	disk_img 	img
){
	if (dir == 0) return -1;
	if (name == 0) return -2;

	// Check alignment
	if ((img.block_size % 512) != 0
	|| (img.disk_size % img.block_size) != 0){
		return -3;
	}

	const char* ext = type_to_str(img.type);
	unsigned long long fullname_len = 
		strlen(dir) + 1 + strlen(name) + strlen(ext) + 1;
	char* fullname = malloc(fullname_len);

	strcpy_s(fullname, fullname_len, dir);
	strcat_s(fullname, fullname_len, "\\");
	strcat_s(fullname, fullname_len, name);
	strcat_s(fullname, fullname_len, ext);

	HANDLE df = CreateFileA(
		fullname,
		GENERIC_READ | GENERIC_WRITE,
		0,
		NULL,
		CREATE_ALWAYS,
		FILE_ATTRIBUTE_NORMAL,
		NULL);
	if (df == INVALID_HANDLE_VALUE){
		return -4;
	}

	// Set EOF to img.disk_size
	if (!SetFilePointerEx(df, (LARGE_INTEGER){.QuadPart = img.disk_size}, NULL, 0 /* FILE_BEGIN */)
	|| !SetEndOfFile(df)
	|| SetFilePointer(df, 0, NULL, 0 /* FILE_BEGIN */) != 0){
		return -5;
	}

	// Early return (no writing)
	if (img.data == 0 || img.data_n == 0) return 0;

	uint32_t i = 0;
	disk_reg* reg = 0;
	do{
		reg = img.data[i++];
		// Offset to requested by reg* lba
		SetFilePointerEx(
			df,
			(LARGE_INTEGER){.QuadPart = img.block_size * reg->start},
			NULL,
			0 /* FILE_BEGIN */);
		// Write to lba
		WriteFile(
			df,
			reg->data,
			reg->data_size,
			NULL,
			NULL);
	} while(i < img.data_n);

	return 0;
}

