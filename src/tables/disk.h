#include "mkimg.h"

typedef struct{
	char 		head;
	char 		sector : 6;
	char 		cylinder_hi : 2;
	char 		cylinder_lo;
} chs_t;

typedef uint64_t lba64_t;
typedef uint32_t lba32_t;

enum disk_type{
	img = 0,
	//iso = 1,
	//qcow = 1,
};
const static char* type_to_str(enum disk_type type){
	switch(type){
	case img:
		return ".img";
	default:
		return "";
	}
}

typedef struct _disk_reg{
	lba64_t start;
	lba64_t end;
	void* data;
	uint64_t data_size;
} disk_reg;

void _add_disk_region(
	lba64_t start,
	lba64_t end,
	void* data,
	uint64_t data_size,
	uint32_t* arr_n,
	disk_reg*** arr
);

typedef struct{
	enum disk_type 	type;
 	// Should follow n^2 * 512 where n -> count of 512 sized blocks
	uint64_t  	block_size;
	uint64_t  	disk_size;
	uint32_t  	data_n;
	disk_reg**	data;
} disk_img;

int disk_save(
	char* dir,
	char* name,
	disk_img img
);

