#include <stdio.h>
#include <stdlib.h>

#define N_SMALL  1048576    // 2^20
#define N_MEDIUM 16777216   // 2^24
#define N_LARGE  1073741824 // 2^30

extern int c_test();
extern void asmhello();

float* allocateArray(int size, int* error, char* name);
void freeArray(float* array, char* name);

int main() {
	float a;
	int error = 0; // if there has been an error allocating the arrays

	float* xSmall = allocateArray(N_SMALL, &error, "xSmall");
	float* ySmall = allocateArray(N_SMALL, &error, "ySmall");
	float* zSmall = allocateArray(N_SMALL, &error, "zSmall");
	float* xMedium = allocateArray(N_MEDIUM, &error, "xMedium");
	float* yMedium = allocateArray(N_MEDIUM, &error, "yMedium");
	float* zMedium = allocateArray(N_MEDIUM, &error, "zMedium");
	float* xLarge = allocateArray(N_LARGE, &error, "xLarge");
	float* yLarge = allocateArray(N_LARGE, &error, "yLarge");
	float* zLarge = allocateArray(N_LARGE, &error, "zLarge");

	if (error) {
		printf("Exiting program due to error allocating space\n");
		return 1;
	}

	c_test();
	asmhello();

	freeArray(xSmall, "xSmall");
	freeArray(ySmall, "ySmall");
	freeArray(zSmall, "zSmall");
	freeArray(xMedium, "xMedium");
	freeArray(yMedium, "yMedium");
	freeArray(zMedium, "zMedium");
	freeArray(xLarge, "xLarge");
	freeArray(yLarge, "yLarge");
	freeArray(zLarge, "zLarge");

	printf("Freeing succeeded\n");

	return 0;
}

float* allocateArray(int size, int* error, char* name) {
	// don't allocate space if there has already been an error
	if (*error) {
		return NULL;
	}

	float* arr = (float*)malloc(size * sizeof(float));
	
	if (arr == NULL) {
		printf("Error: Failed to allocate space for %s\n", name);
		*error = 1;
	}

	return arr;
}

void freeArray(float* array, char* name) {
	free(array);
	printf("%s has been successfully freed\n", name);
}