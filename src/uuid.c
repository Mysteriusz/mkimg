#include "uuid.h"
#include <stdlib.h>
#include <string.h>

#define uuid_gen(version) uuid_gen##version()

uuid_t uuid_gen_4(void){
	uuid_t buf = {0};
	char* buf_p = (char*)&buf;

	// Generate random bits
	buf_p[0] = rand();
	buf_p[32] = rand();
	buf_p[64] = rand();
	buf_p[96] = rand();

	// Embedded predefined data
	uint8_t sig = buf.clock_seq_hi_and_reserved;
	buf.clock_seq_hi_and_reserved |= (0b10 << 6);
	buf.time_hi_and_version |= UUID_V4_VER;

	return buf;
}

char* _strto(char* org, char to){
	if (org == 0) return 0;
	
	char* end = org;
	while(*end != '\0' && *end != to) end++;

	int dist = end - org + 1;
	char* buf = malloc(dist + 1);
	memcpy(buf, org, dist);
	buf[dist - 1] = '\0';

	return buf;
}

//#include <stdio.h>
uuid_t str_to_uuid(
	char (*uid_str)[37]
){
	uuid_t buf = {0};

	char* curr = *uid_str;
	char* hex = 0;

	// First 4 bytes (time_low)
	hex = _strto(curr, '-');
	buf.time_low = strtoul(hex, NULL, 16);
	curr += 9; // Skip 8 hex characters and '-' (00000000-) 

	free(hex);

	hex = _strto(curr, '-');
	buf.time_mid = strtoul(hex, NULL, 16);
	curr += 5; // Skip 4 hex characters and '-' (0000-) 

	free(hex);

	hex = _strto(curr, '-');
	buf.time_hi_and_version = strtoul(hex, NULL, 16);
	curr += 5; // Skip 4 hex characters and '-' (0000-) 

	free(hex);

	hex = _strto(curr, '-');
	unsigned long long res = strtoul(hex, NULL, 16);

	buf.clock_seq_hi_and_reserved = res;
	buf.clock_seq_low = (res >> 8);

	curr += 5; // Skip 4 hex characters and '-' (0000-) 

	free(hex);

	// Read last part (6 nodes)
	res = strtoull(curr, NULL, 16);
	for (char i = 6; i > 0; i--){
		buf.node[6 - i] = (res >> 8 * (i - 1));
	}

	return buf;
}

