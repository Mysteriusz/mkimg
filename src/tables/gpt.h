#include "mkimg.h"
#include "uuid.h"
#include "disk.h"

struct gpt_part{
	guid_t		type_guid;
	guid_t		unique_guid;
	lba64_t		first_lba;
	lba64_t		last_lba;
	uint64_t	attributes;
	wchar_t		name[36];
};

struct gpt{
	uint64_t	signature;
	uint32_t	revision;
	uint32_t	size;
	uint32_t	checksum;
	uint32_t	reserved0;
	lba64_t		current_lba;
	lba64_t		backup_lba;
	lba64_t		first_lba;
	lba64_t		last_lba;
	guid_t		guid;
	lba64_t		array_lba;
	uint32_t	part_count;
	uint32_t	part_size;
	uint32_t	part_crc;
};

struct gpt* _gpt_init(
	void
);

