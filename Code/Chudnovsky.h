void chudnovsky(mpf_t pi) {
    mpz_t tempSum, upperFactorial, upperProduct, upperSum, lowerFactorial, pureFactorial, lowerExp;
    mpz_inits(tempSum, upperFactorial, upperProduct, upperSum, lowerFactorial, pureFactorial, lowerExp, NULL);

    int terms = ceil(DIGITS / 14.0);

    mpf_t sum, term, temp;
    mpf_inits(sum, term, temp, NULL);

    for (int k = 0; k < terms; k++) {
        //Computing the Numerator
        long alt = pow(-1, k);
        int temp1 = 6 * k;
        mpz_fac_ui(upperFactorial, temp1);
        mpz_set_ui(upperSum, 545140134UL);
        mpz_mul_ui(upperSum, upperSum, k);
        mpz_add_ui(upperSum, upperSum, 13591409UL);

        if (alt < 1)
            mpz_neg(tempSum, upperFactorial);
        else
            mpz_set(tempSum, upperFactorial);
        mpz_mul(tempSum, tempSum, upperSum);

        //Computing the Denominator
        mpz_fac_ui(lowerFactorial, 3 * k);
        mpz_fac_ui(pureFactorial, k);
        mpz_pow_ui(pureFactorial, pureFactorial, 3);

        mpz_set_ui(lowerExp, 640320UL);
        mpf_set_z(temp, lowerExp);
        unsigned long exponent = 3 * k * 2 + 3;
        mpf_pow_ui(term, temp, exponent);
        mpf_sqrt(term, term);

        mpf_set_z(temp, pureFactorial);
        mpf_mul(term, temp, term);
        mpf_set_z(temp, lowerFactorial);
        mpf_mul(term, temp, term);

        //Performing division and adding
        mpf_set_z(temp, tempSum);
        mpf_div(term, temp, term);
        mpf_add(sum, sum, term);
    }

    //gmp_printf("sum: %.Ff\n", sum);

    mpf_mul_ui(sum, sum, 12UL);
    mpf_set_ui(term, 1UL);
    mpf_div(pi, term, sum);

    mpf_clears(sum, term, temp, NULL);
    mpz_clears(tempSum, upperFactorial, upperProduct, upperSum, lowerFactorial, pureFactorial, lowerExp, NULL);
    return;
}