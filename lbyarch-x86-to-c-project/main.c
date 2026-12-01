#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N_SMALL  1048576    // 2^20
#define N_MEDIUM 16777216   // 2^24
#define N_LARGE  536870912  // 2^29
#define MIN_FLOAT -1000.0f // minimum value for random float
#define MAX_FLOAT 1000.0f  // maximum value for random float

extern void C_SAXPY(float a, float* x, float* y, float* z, int n);
extern void x86_SAXPY(float a, float* x, float* y, float* z, int n);

float* allocateArray(int size, int* error, char* name);
float* initializeArray(int size, int* error, char* name);
void freeArray(float** array, char* name);
float makeRandomFloat();
void printArrayHead(float* arr, char* name);
void doCorrectnessCheck(float* arr_C, float* arr_x86, int size);

int main() {
	srand((unsigned int)time(NULL)); // for generating random values

	float a;
	int error = 0; // if there has been an error allocating the arrays
	clock_t startTime, endTime;
	double secondsElapsed;

	float* xSmall = initializeArray(N_SMALL, &error, "xSmall");
	float* ySmall = initializeArray(N_SMALL, &error, "ySmall");
	float* zSmall_C = allocateArray(N_SMALL, &error, "zSmall_C");
	float* zSmall_x86 = allocateArray(N_SMALL, &error, "zSmall_x86");
	float* xMedium = initializeArray(N_MEDIUM, &error, "xMedium");
	float* yMedium = initializeArray(N_MEDIUM, &error, "yMedium");
	float* zMedium_C = allocateArray(N_MEDIUM, &error, "zMedium_C");
	float* zMedium_x86 = allocateArray(N_MEDIUM, &error, "zMedium_x86");
	float* xLarge = initializeArray(N_LARGE, &error, "xLarge");
	float* yLarge = initializeArray(N_LARGE, &error, "yLarge");
	float* zLarge_C = allocateArray(N_LARGE, &error, "zLarge_C");
	float* zLarge_x86 = allocateArray(N_LARGE, &error, "zLarge_x86");

	if (error) {
		printf("Exiting program due to error\n");
		return 1;
	}

	printf("\n=============== START OF TESTING ===============\n");

	// SMALL VECTOR SIZE
	printf("\nSmall vector size:\n");
	a = makeRandomFloat();

	startTime = clock();
	C_SAXPY(a, xSmall, ySmall, zSmall_C, N_SMALL);
	endTime = clock();
	secondsElapsed = (double)(endTime - startTime) / CLOCKS_PER_SEC;
	printArrayHead(zSmall_C, "C");
	printf("Time taken for C: %f seconds\n", secondsElapsed);

	startTime = clock();
	x86_SAXPY(a, xSmall, ySmall, zSmall_x86, N_SMALL);
	endTime = clock();
	secondsElapsed = (double)(endTime - startTime) / CLOCKS_PER_SEC;
	printArrayHead(zSmall_x86, "x86");
	printf("Time taken for x86: %f seconds\n", secondsElapsed);
	doCorrectnessCheck(zSmall_C, zSmall_x86, N_SMALL);
	
	// MEDIUM VECTOR SIZE
	printf("\nMedium vector size:\n");
	a = makeRandomFloat();

	startTime = clock();
	C_SAXPY(a, xMedium, yMedium, zMedium_C, N_MEDIUM);
	endTime = clock();
	secondsElapsed = (double)(endTime - startTime) / CLOCKS_PER_SEC;
	printArrayHead(zMedium_C, "C");
	printf("Time taken for C: %f seconds\n", secondsElapsed);

	startTime = clock();
	x86_SAXPY(a, xMedium, yMedium, zMedium_x86, N_MEDIUM);
	endTime = clock();
	secondsElapsed = (double)(endTime - startTime) / CLOCKS_PER_SEC;
	printArrayHead(zMedium_x86, "x86");
	printf("Time taken for x86: %f seconds\n", secondsElapsed);
	doCorrectnessCheck(zMedium_C, zMedium_x86, N_MEDIUM);

	// LARGE VECTOR SIZE
	printf("\nLarge vector size:\n");
	a = makeRandomFloat();

	startTime = clock();
	C_SAXPY(a, xLarge, yLarge, zLarge_C, N_LARGE);
	endTime = clock();
	secondsElapsed = (double)(endTime - startTime) / CLOCKS_PER_SEC;
	printArrayHead(zLarge_C, "C");
	printf("Time taken for C: %f seconds\n", secondsElapsed);

	startTime = clock();
	x86_SAXPY(a, xLarge, yLarge, zLarge_x86, N_LARGE);
	endTime = clock();
	secondsElapsed = (double)(endTime - startTime) / CLOCKS_PER_SEC;
	printArrayHead(zLarge_x86, "x86");
	printf("Time taken for x86: %f seconds\n", secondsElapsed);
	doCorrectnessCheck(zLarge_C, zLarge_x86, N_LARGE);

	printf("\n=============== END OF TESTING ===============\n\n");

	freeArray(&xSmall, "xSmall");
	freeArray(&ySmall, "ySmall");
	freeArray(&zSmall_C, "zSmall_C");
	freeArray(&zSmall_x86, "zSmall_x86");
	freeArray(&xMedium, "xMedium");
	freeArray(&yMedium, "yMedium");
	freeArray(&zMedium_C, "zMedium_C");
	freeArray(&zMedium_x86, "zMedium_x86");
	freeArray(&xLarge, "xLarge");
	freeArray(&yLarge, "yLarge");
	freeArray(&zLarge_C, "zLarge_C");
	freeArray(&zLarge_x86, "zLarge_x86");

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

// Checks if x86 array matches C array completely
void doCorrectnessCheck(float* arr_C, float* arr_x86, int size) {
	for (int i = 0; i < size; i++) {
		if (arr_C[i] != arr_x86[i]) {
			printf("The x86-64 kernel output is incorrect\n");
			return;
		}
	}
	printf("The x86-64 kernel output is correct\n");
}
