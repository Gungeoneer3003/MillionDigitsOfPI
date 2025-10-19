void ramanujan(mpf_t pi) {
	int terms = ceil(DIGITS / 7.75);		//The page says it's 8 digits per term, but it starts failing at 8

	mpz_t fourFact, prod, factExp, fourExp;
	mpz_inits(fourFact, prod, factExp, fourExp, NULL);

	mpf_t sum, term, factor;
	mpf_inits(sum, term, factor, NULL);
	

	for (unsigned int k = 0, simpleAdd = 0, simpleProd = 0; k < terms; k++, simpleAdd += 26390, simpleProd += 4) {
		mpz_fac_ui(fourFact, simpleProd);
		mpz_set_ui(prod, 1103); 
		mpz_add_ui(prod, prod, simpleAdd); 
		mpz_mul(fourFact, fourFact, prod); 

		mpz_fac_ui(factExp, k);
		mpz_pow_ui(factExp, factExp, 4UL);
		mpz_set_ui(fourExp, 396);
		mpz_pow_ui(fourExp, fourExp, simpleProd); 
		mpz_mul(factExp, factExp, fourExp);

		mpf_set_z(factor, factExp);
		mpf_set_z(term, fourFact);

		mpf_div(term, term, factor); 
		mpf_add(sum, sum, term);
	}

	mpf_sqrt_ui(term, 2UL);
	mpf_mul_ui(term, term, 2);
	mpf_set_ui(factor, 9801);
	mpf_div(factor, term, factor);

	mpf_mul(sum, sum, factor);
	mpf_ui_div(pi, 1, sum);

	mpz_clears(fourFact, prod, factExp, fourExp, NULL);  
	mpf_clears(sum, term, factor, NULL); 

	return;
}
