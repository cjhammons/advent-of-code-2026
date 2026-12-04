#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int *read_ints(const char *path, int *out_count) {
	FILE *data = fopen(path, "r");
	if (!data) return NULL;

	int capacity = 16;
	int count = 0;
	int *nums = malloc(capacity * sizeof *nums);
	if (!nums) {
		fclose(data);
		return NULL;
	}

	int value;
	//fscanf with `%d` skips whtiespace
	while (fscanf(data, "%d", &value) == 1) {
		if (count == capacity){
			capacity *= capacity;
			int *tmp = realloc(nums, capacity * sizeof *nums);
			if (!tmp) {
				free(nums);
				fclose(data);
				return NULL;
			}
			nums = tmp;
		}
		nums[count++] = value;
	}

	fclose(data);
	*out_count = count;
	return nums;
}

int cmp_init(const void *a, const void *b) {
	int x = *(const int *)a;
	int y = *(const int *)b;
	return (x > y) - (x < y);
}

int multiply_top_three(int *countArray){
	int top_id[3] = {-1, -1, -1};
	for (int id = 0; id < 999; id++) {
		int occ = countArray[id];
		for (int j = 0; j < 3; j++) {
			if (top_id[j] < 0 || occ > countArray[top_id[j]]) {
				for (int k = 2; k > j; k--)
					top_id[k] = top_id[k - 1];
				top_id[j] = id;
				break;
			}
		}
	}
		
	return top_id[0] * top_id[1] * top_id[2];
}


int main() {
	int count;
	int *nums = read_ints("input1.txt", &count);
	if (!nums) {
		printf("Error reading from file");
		exit(1);
	}

	int countArray[999] = {0}; //We know all inputs are 3 digit numbers

	for (int i = 0; i < count; i++) {
		countArray[nums[i]] += 1;
	}

	int result = multiply_top_three(countArray);
	printf("Answer is: %d", result);
}


