#include "mkimg.h"
#include "disk.h"

enum mbr_part_type : uint8_t{
	PART_HYBR_GPT = 0xed, // GPT hybrid MBR
	PART_PROT_GPT = 0xee, // GPT protective MBR
};

;
#pragma pack(push, 1)
struct mbr_part{
	uint8_t 		status;
	chs_t			first_chs;
	enum mbr_part_type 	type;
	chs_t			last_chs;
	lba32_t			first_lba;
	lba32_t			sect_count;
};
#define MBR_PART_COUNT 	4 // Four partitions in an MBR table
struct mbr{
	char 		bootstrap[446];
	struct mbr_part	parts[MBR_PART_COUNT];
	uint16_t	signature;
};
#pragma pack(pop)

struct mbr* _mbr_init(
	char 		bootstrap[446]
);

int mbr_write_part(
	struct mbr* 		mbr,
	uint8_t 		index,
	enum mbr_part_type 	type,
	lba32_t 		start_lba,
	uint64_t 		length
);

void mbr_disp(
	struct mbr*	mbr
);

