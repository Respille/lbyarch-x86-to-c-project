void C_SAXPY(float a, float* x, float* y, float* z, int size) {
	for (int i = 0; i < size; i++) {
		z[i] = a * x[i] + y[i];
	}
}