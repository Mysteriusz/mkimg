#include "mbr.h"
#include "cmd.c"

int main(int argc, char** argv){
	if (check_argv(argc, argv)){
		return 1;
	}
	printf("%s", "\r");

	struct mbr* boot = _mbr_init((char[446]){});
	mbr_write_part(boot, 0, PART_PROT_GPT, 1, MB(512) / 512); // Add only the gpt partition

	uint32_t regs_n = 0;
	disk_reg** regs = 0;
	_add_disk_region(0, 1,
		(void*)boot, sizeof(struct mbr), &regs_n, &regs);

	disk_save("D:\\byteos\\mkimg", "disk", 
		(disk_img){
			.disk_size = MB(512),
			.block_size = 512,
			.type = img,
			.data_n = regs_n,
			.data = regs
		}
	);

	mbr_disp(boot);

	return 0;
}

