#include <stdio.h>

extern int c_test();
extern void asmhello();

int main() {
	c_test();
	asmhello();

	return 0;
}
