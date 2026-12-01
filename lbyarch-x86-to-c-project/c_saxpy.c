void C_SAXPY(float a, float* x, float* y, float* z, int n) {
	for (int i = 0; i < n; i++) {
		z[i] = a * x[i] + y[i];
	}
}