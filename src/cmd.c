#include <stdbool.h>
#include <string.h>

enum val_type_e{
	val_boolean = 0,
	val_string = 1,
	val_digit = 2,
};
typedef struct {
	char* arg;
	int val_type;
}argval_t;
static argval_t ARG_MAP[] = {
	{"-i", val_string}, // Input path
	{"-o", val_string}, // Output path
};
#define map_len (sizeof(ARG_MAP) / sizeof(argval_t))

/*
 	Return values:
	1 -> arg is a marker (val ignored)
	2 -> arg and val are correct
	-1 -> error/not found
*/
static int check_arg(char* arg, char* val){
	if (arg == 0){
		return -1;
	}

	for (int i = 0; i < map_len; i++){
		if (strcmp(ARG_MAP[i].arg, arg) == 0){
			if (ARG_MAP[i].val_type == val_boolean){
				return 1; // one checked
			}else{
				// Validate against val_type
				return 2; // both chced
			}
		}
	}

	return -1;
}

static int check_argv(int argc, char** argv){
	int i = 1;
	int stat = 0;
	while (i < argc){
		stat = check_arg(
			argv[i],
			(i + 1 < argc) 
			? argv[i + 1] : 0);

		if (stat == -1){
			return -1;
		}

		i += stat;
	}

	return 0;
}

