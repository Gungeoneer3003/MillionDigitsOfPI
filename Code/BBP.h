void bbp(mpf_t pi) {
	int terms = DIGITS;
	
	mpz_t exp;
	mpz_init(exp);

	mpf_t var1, var2;
	mpf_inits(var1, var2, NULL);

	for (int k = 0; k < terms; k++) {
		mpz_set_ui(exp, 16UL);
		mpz_pow_ui(exp, exp, k);

		int denom = (8 * k) + 1;
		mpf_set_ui(var1, denom);
		mpf_ui_div(var1, 4UL, var1);

		denom += 3;
		mpf_set_ui(var2, denom);
		mpf_ui_div(var2, 2, var2);
		mpf_sub(var1, var1, var2);

		denom += 1;
		mpf_set_ui(var2, denom);
		mpf_ui_div(var2, 1, var2);
		mpf_sub(var1, var1, var2);
		
		denom += 1;
		mpf_set_ui(var2, denom);
		mpf_ui_div(var2, 1, var2);
		mpf_sub(var1, var1, var2);

		//var2 becomes the exp term
		mpf_set_z(var2, exp);
		mpf_ui_div(var2, 1, var2);
		mpf_mul(var2, var1, var2);

		mpf_add(pi, pi, var2);
	}

	mpz_clear(exp);
	mpf_clears(var1, var2, NULL); 

	return;
}
