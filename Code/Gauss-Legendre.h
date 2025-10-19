void gaussLegendre(mpf_t pi) {
	int terms = log2(DIGITS);
	
	mpf_t a, b, t, newA, newB, newT; //newA refers to a_n+1
	mpf_inits(a, b, t, newA, newB, newT, NULL);

	mpf_set_ui(a, 1);
	
	mpf_set_ui(b, 2);
	mpf_sqrt(b, b);
	mpf_ui_div(b, 1, b);

	mpf_set_ui(t, 4);
	mpf_ui_div(t, 1, t);

	for (unsigned int n = 0, p = 1; n < terms; n++, p *= 2) {
		//set A
		mpf_add(newA, a, b);
		mpf_div_ui(newA, newA, 2);

		//set B
		mpf_mul(newB, a, b);
		mpf_sqrt(newB, newB);
		
		//set T
		mpf_sub(newT, a, newA);
		mpf_pow_ui(newT, newT, 2UL);
		mpf_mul_ui(newT, newT, p);
		mpf_sub(newT, t, newT);

		//Shift from new to old
		mpf_set(a, newA);
		mpf_set(b, newB); 
		mpf_set(t, newT); 
	}

	mpf_add(pi, a, b);
	mpf_pow_ui(pi, pi, 2UL);
	mpf_mul_ui(t, t, 4);
	mpf_div(pi, pi, t);

	mpf_clears(a, b, t, newA, newB, newT, NULL);
	return;
}