#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<gmp.h>
#include<iostream>
#include<time.h>
#include<stddef.h>

void wallis_product(mpz_t n, mpz_t result) {
	//upper = n
	mpz_t upper;
	mpz_init_set(upper, n);
	mpz_t lower;
	mpz_init(lower);
	mpz_add(lower, n, n);
	//lower = 2n+1
	mpz_add_ui(lower, lower, 1);
	//upper += lower
	mpz_add(upper, upper, lower);
	//n--
	mpz_sub_ui(n, n, 1);

	while (mpz_cmp_ui(n, 0) > 0) {
		mpz_mul(upper, upper, n);
		mpz_t s;
		mpz_init_set(s, n);
		//s=2n+1
		mpz_add(s, s, n);
		mpz_add_ui(s, s, 1);
		//lower*=s
		mpz_mul(lower, lower, s);
		//upper+=lower;
		mpz_add(upper, upper, lower);
		//n--
		mpz_sub_ui(n, n, 1);
	}

	size_t sz = mpz_sizeinbase(lower, 10);
	//upper*=2
	mpz_add(upper, upper, upper);

	mpz_t ten;
	mpz_init_set_ui(ten, 10);
	mpz_pow_ui(ten, ten, sz);

	mpz_mul(upper, upper, ten);
	mpz_div(result, upper, lower);
}


int main() {
	clock_t start, finish;
	start = clock();
	int m = 100000;
	mpz_t n, result;
	mpz_init(n);
	mpz_init(result);
	mpz_init_set_ui(n, m);

	wallis_product(n, result);
	size_t sz = mpz_sizeinbase(result, 10);

	finish = clock();
	gmp_printf("pi = %Zd\n", result);
	printf("iterate: %d, digits: %llu, time is :%lfms\n", m, sz, (double)(finish - start));

	return 0;
}