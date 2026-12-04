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

void get_answers(int *countArray){
	int top_id[3] = {-1, -1, -1};
	int bottom_id[3] = {9999, 9999, 9999};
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
				
		for (int j = 0; j < 3; j++) {
			if (occ > 0 && (bottom_id[j] == 9999 || occ < countArray[bottom_id[j]])) {
				for (int k = 2; k > j; k--) 
					bottom_id[k] = bottom_id[k-1];
				bottom_id[j] = id;
				break;
			}
		}
	}

	int result_p1 = top_id[0] * top_id[1] * top_id[2];
	printf("Part 1 answer is %d: ",result_p1);

	int result_p2 = bottom_id[0] * bottom_id[1] * bottom_id[2];
	printf("Part 2 answer id %d: ", result_p2);


}

int main() {
	int count;
	int *nums = read_ints("input1.txt", &count);
	if (!nums) {
		printf("Error reading from file");
		exit(1);
	}

	int countArray[1000] = {0}; //We know all inputs are 3 digit numbers

	for (int i = 0; i < count; i++) {
		countArray[nums[i]] += 1;
	}

	get_answers(countArray);
	free(nums);
}


