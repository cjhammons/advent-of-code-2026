#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *read_instructions(const char *path, size_t *out_len) {
	FILE *f = fopen("input.txt", "r");
	if (!f) return NULL;

	char *arr = NULL;
	size_t len = 0, cap = 0;
	int c; 

	while ((c = fgetc(f)) != EOF) {
		if (len==cap) {
			cap = cap ? cap * 2 : 1024;
			arr = realloc(arr, cap);
			if (!arr) {
				perror("realloc");
				fclose(f);
				exit(1);
			}
		}
		arr[len++] = (char)c;
	}
	fclose(f);
	*out_len = len;
	return arr;
}

int main(void) {
	size_t len;
	char *instructions = read_instructions("input.txt", &len); 
	
	int distance = 0;
	int rel_index = 0;
	char *field_seg = "roygbiv";
	int field_seg_len = 7;
	for (size_t i = 0; i < len; i++) {
		char next = instructions[i];
		if (!strchr("roygbiv", next)) continue;
		char current = field_seg[rel_index];
		while (next != current) {
			rel_index += 1;
			distance += 1;
			if (rel_index >= field_seg_len) {
				rel_index = 0;
			}
			current = field_seg[rel_index];
			printf("Current: %c. Next: %c", current, next); 
		}
	}

	printf("Distance Traveled: %d", distance);
	free(instructions);
	return 0;
}
