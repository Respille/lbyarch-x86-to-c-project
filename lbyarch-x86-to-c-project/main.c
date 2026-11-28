#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N_SMALL  1048576    // 2^20
#define N_MEDIUM 16777216   // 2^24
#define N_LARGE  1073741824 // 2^30
#define MIN_FLOAT -1000.0f // minimum value for random float
#define MAX_FLOAT 1000.0f  // maximum value for random float

extern void C_SAXPY(float a, float* x, float* y, float* z, int size);
extern void x86_SAXPY(float a, float* x, float* y, float* z, int size);

float* allocateArray(int size, int* error, char* name);
float* initializeArray(int size, int* error, char* name);
void freeArray(float** array, char* name);
float makeRandomFloat();
void printArrayHead(float* arr, char* name);
void resetArray(float* arr, int size);

int main() {
	srand((unsigned int)time(NULL)); // for generating random values

	float a;
	int error = 0; // if there has been an error allocating the arrays
	clock_t startTime, endTime;
	double secondsElapsed;

	float* xSmall = initializeArray(N_SMALL, &error, "xSmall");
	float* ySmall = initializeArray(N_SMALL, &error, "ySmall");
	float* zSmall = allocateArray(N_SMALL, &error, "zSmall");
	float* xMedium = initializeArray(N_MEDIUM, &error, "xMedium");
	float* yMedium = initializeArray(N_MEDIUM, &error, "yMedium");
	float* zMedium = allocateArray(N_MEDIUM, &error, "zMedium");
	float* xLarge = initializeArray(N_LARGE, &error, "xLarge");
	float* yLarge = initializeArray(N_LARGE, &error, "yLarge");
	float* zLarge = allocateArray(N_LARGE, &error, "zLarge");

	printf("\n=============== START OF TESTING ===============\n");

	// SMALL VECTOR SIZE
	printf("\nSmall vector size:\n");
	a = makeRandomFloat();

	resetArray(zSmall, N_SMALL);
	startTime = clock();
	C_SAXPY(a, xSmall, ySmall, zSmall, N_SMALL);
	endTime = clock();
	secondsElapsed = (double)(endTime - startTime) / CLOCKS_PER_SEC;
	printArrayHead(zSmall, "C");
	printf("Time taken for C: %f seconds\n", secondsElapsed);

	resetArray(zSmall, N_SMALL);
	startTime = clock();
	x86_SAXPY(a, xSmall, ySmall, zSmall, N_SMALL);
	endTime = clock();
	secondsElapsed = (double)(endTime - startTime) / CLOCKS_PER_SEC;
	printArrayHead(zSmall, "x86");
	printf("Time taken for x86: %f seconds\n", secondsElapsed);
	
	// MEDIUM VECTOR SIZE
	printf("\nMedium vector size:\n");
	a = makeRandomFloat();

	resetArray(zMedium, N_MEDIUM);
	startTime = clock();
	C_SAXPY(a, xMedium, yMedium, zMedium, N_MEDIUM);
	endTime = clock();
	secondsElapsed = (double)(endTime - startTime) / CLOCKS_PER_SEC;
	printArrayHead(zMedium, "C");
	printf("Time taken for C: %f seconds\n", secondsElapsed);

	resetArray(zMedium, N_MEDIUM);
	startTime = clock();
	x86_SAXPY(a, xMedium, yMedium, zMedium, N_MEDIUM);
	endTime = clock();
	secondsElapsed = (double)(endTime - startTime) / CLOCKS_PER_SEC;
	printArrayHead(zMedium, "x86");
	printf("Time taken for x86: %f seconds\n", secondsElapsed);

	// LARGE VECTOR SIZE
	printf("\nLarge vector size:\n");
	a = makeRandomFloat();

	resetArray(zMedium, N_MEDIUM);
	startTime = clock();
	C_SAXPY(a, xLarge, yLarge, zLarge, N_LARGE);
	endTime = clock();
	secondsElapsed = (double)(endTime - startTime) / CLOCKS_PER_SEC;
	printArrayHead(zLarge, "C");
	printf("Time taken for C: %f seconds\n", secondsElapsed);

	resetArray(zMedium, N_MEDIUM);
	startTime = clock();
	x86_SAXPY(a, xLarge, yLarge, zLarge, N_LARGE);
	endTime = clock();
	secondsElapsed = (double)(endTime - startTime) / CLOCKS_PER_SEC;
	printArrayHead(zLarge, "x86");
	printf("Time taken for x86: %f seconds\n", secondsElapsed);

	printf("\n=============== END OF TESTING ===============\n\n");

	freeArray(&xSmall, "xSmall");
	freeArray(&ySmall, "ySmall");
	freeArray(&zSmall, "zSmall");
	freeArray(&xMedium, "xMedium");
	freeArray(&yMedium, "yMedium");
	freeArray(&zMedium, "zMedium");
	freeArray(&xLarge, "xLarge");
	freeArray(&yLarge, "yLarge");
	freeArray(&zLarge, "zLarge");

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

	printf("Space successfully allocated for %s\n", name);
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

	printf("%s array has been initialized\n", name);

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

// Prints first 10 elements of a float array
void printArrayHead(float* arr, char* name) {
	printf("%8s: ", name);
	for (int i = 0; i < 10; i++) {
		printf("%.6f ", arr[i]);
	}
	printf("\n");
}

// Sets all elements in an array to 0
void resetArray(float* arr, int size) {
	for (int i = 0; i < size; i++) {
		arr[i] = 0.0;
	}
}