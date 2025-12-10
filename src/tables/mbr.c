#include "mbr.h"

struct mbr* _mbr_init(
	char 		bootstrap[446]
){
	struct mbr* mbr = calloc(1, sizeof(struct mbr));
	memcpy(mbr->bootstrap, bootstrap, 446);
	mbr->signature = 0xaa55;

	return mbr;
}
int mbr_write_part(
	struct mbr* 	mbr,
	unsigned char 	index,
	uint8_t 	type,
	lba32_t 	start_lba,
	uint64_t 	length
){
	if (mbr == 0) return -1;
	if (index > MBR_PART_COUNT) return -2;
	if (length == 0) return -3;

	mbr->parts[index].first_lba = start_lba;
	mbr->parts[index].sect_count = length;
	mbr->parts[index].type = type;
	mbr->parts[index].status = 0x80;
	mbr->parts[index].first_chs = (chs_t){0};
	mbr->parts[index].last_chs = (chs_t){0};

	return 0;
}

void mbr_disp(
	struct mbr*	mbr
){
	free(mbr);
}

