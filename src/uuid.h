#include "mkimg.h"

// 00000000-0000-0000-0000-000000000000
typedef struct{
	uint32_t	time_low; // -
	uint16_t	time_mid; // -
	uint16_t	time_hi_and_version; // -
	uint8_t		clock_seq_hi_and_reserved;
	uint8_t		clock_seq_low; // -
	uint8_t		node[6];	
} uuid_t;

#define UUID_V4_VER (0b0100 << 12)

typedef uuid_t guid_t;

uuid_t uuid_gen_4(
	void
);
uuid_t str_to_uuid(
	char (*uid_str)[37] // Format with '-' character
);

