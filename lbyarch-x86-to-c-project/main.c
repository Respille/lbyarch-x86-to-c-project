#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N_SMALL  1048576    // 2^20
#define N_MEDIUM 16777216   // 2^24
#define N_LARGE  1073741824 // 2^30
#define MIN_FLOAT -1000.0 // minimum value for random float
#define MAX_FLOAT 1000.0  // maximum value for random float

extern int c_test();
extern void asmhello();

float* allocateArray(int size, int* error, char* name);
float* initializeArray(int size, int* error, char* name);
void freeArray(float** array, char* name);
float makeRandomFloat();

int main() {
	srand((unsigned int)time(NULL));

	float a;
	int error = 0; // if there has been an error allocating the arrays

	float* xSmall = initializeArray(N_SMALL, &error, "xSmall");
	float* ySmall = initializeArray(N_SMALL, &error, "ySmall");
	float* zSmall = allocateArray(N_SMALL, &error, "zSmall");
	float* xMedium = initializeArray(N_MEDIUM, &error, "xMedium");
	float* yMedium = initializeArray(N_MEDIUM, &error, "yMedium");
	float* zMedium = allocateArray(N_MEDIUM, &error, "zMedium");
	float* xLarge = initializeArray(N_LARGE, &error, "xLarge");
	float* yLarge = initializeArray(N_LARGE, &error, "yLarge");
	float* zLarge = allocateArray(N_LARGE, &error, "zLarge");

	if (error) {
		printf("Exiting program due to error allocating space\n");
		return 1;
	}

	c_test();
	asmhello();

	freeArray(&xSmall, "xSmall");
	freeArray(&ySmall, "ySmall");
	freeArray(&zSmall, "zSmall");
	freeArray(&xMedium, "xMedium");
	freeArray(&yMedium, "yMedium");
	freeArray(&zMedium, "zMedium");
	freeArray(&xLarge, "xLarge");
	freeArray(&yLarge, "yLarge");
	freeArray(&zLarge, "zLarge");

	printf("Freeing succeeded\n");

	return 0;
}

// Allocate space for an array of floats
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

// Initialize an array of floats with random values
float* initializeArray(int size, int* error, char* name) {
	// don't initialize if there has already been an error
	if (*error) {
		return NULL;
	}

	float* arr = allocateArray(size, error, name);

	for (int i = 0; i < size; i++) {
		arr[i] = makeRandomFloat();
	}

	return arr;
}

// Frees up the space allocated for an array of floats
void freeArray(float** array, char* name) {
	free(*array);
	*array = NULL;
	printf("%s has been successfully freed\n", name);
}

// Returns a random float between MIN_FLOAT and MAX_FLOAT
float makeRandomFloat() {
	float orig = (float)rand() / RAND_MAX; // between 0 and 1
	return MIN_FLOAT + orig * (MAX_FLOAT - MIN_FLOAT);
}