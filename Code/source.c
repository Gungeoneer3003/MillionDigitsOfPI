/*
CIST 037 Spring 2025
Extra-Credit
Description: This program finds pi to 1 million digits and how long it takes for four different algorithms
Input: MillionPi.txt, the four given header files, and setting the proper amount of digits
Output: Four files containing one million digits of pi and the execution times in three forms for each algorithm
Student: Chris Amey
Professor: Dr. Taikyu Liu
Known bugs: Ramanujan's Series failed for lower testing of pi at 8 digits per term, so 7.75 is used instead
Date: 5/11/2025
*/

//Note: lower testing is defined as 10000 (E+4) or 100000 (E+5) digits of pi, where higher testing is 1 million (E+6) digits

/*
AI in the form of ChatGPT was used to help create this project.
ChatGPT provided help in installing the GMP library and learning how to use it,
helping create the verify function, and helped in debugging errors 
such as stack overflow and GMP memory allocation
*/


#include <stdio.h>
#include <gmp.h>
#include <math.h>	//Used for rounding and log
#include <stdlib.h> //Used for exiting the code for failures
#include <time.h> //Used for keeping time of function execution

#define DIGITS 1000000
#define REFERENCE_FILE "MillionPi.txt"

#include "Chudnovsky.h"
#include "Gauss-Legendre.h"
#include "BBP.h"
#include "Ramanujan.h"

//Function prototypes
char* fileCreation(mpf_t piVar, int n);
int verify(const char* fileName);

int main(void) {
	//Create GMP vars
	mpf_set_default_prec(5 * DIGITS);
	mpf_t piVar; 
	mpf_init(piVar); 

	//Create vars
	clock_t start, stop;
	double seconds, minutes;
	int hours, verified;

	//Create function array vars
	void (*func[])(mpf_t) = { chudnovsky, gaussLegendre, bbp, ramanujan };
	char* Names[] = { "Chudnovsky Algorithm", "Gauss Legendre Algorithm", "Bailey-Borwein-Plouffe (BBP) Formula", "Ramanujan's Series"};
	int funcCount = sizeof(func) / sizeof(func[0]);
	
	//Introduce Program
	printf("This program will test the speed of certain algorithms to calculate 1 million digits of pi.\n");
	printf("The following algorithms will be tested:\n");
	for (int i = 0; i < funcCount; i++) {
		printf("\t%d. %s\n", i + 1, Names[i]);
	}
	printf("Note: Ramanujan's Series allows for 7.75 digits per term instead of 8 digits due to failure during lower testing.\n");
	printf("\n\n");

	//Start loop of each algorithm
	for (int i = 0; i < funcCount; i++) {
		//Set up
		mpf_set_ui(piVar, 0);
		printf("Now Testing: %s\n", Names[i]);
		printf("Computing...\t");

		//Start execution
		start = clock();
		func[i](piVar);
		stop = clock();

		printf("success\n");

		//Calculate timing and print
		seconds = (double)(stop - start) / CLOCKS_PER_SEC;
		minutes = seconds / 60;
		hours = minutes / 60;

		printf("Execution time: %02d:%02d \t\t %.5f minutes \t\t %.5f seconds\n", hours, (int)round(minutes) % 60, minutes, seconds);
		printf("Verifying...\t");

		//Create file and fileName
		char* fileName = fileCreation(piVar, i);

		//Verify that the file is correct
		//Note: The file is still present in case of failure, so it's possible to analyze it in case of failure
		verified = verify(fileName); 
		if(verified) 
			printf("\t\tSuccess\n"); 
		else
			printf("\t\tFailure...\n");

		//Set up for next
		printf("\n\n");
	}
	
	printf("All tests complete, now concluding program.\n");
	mpf_clear(piVar); 
	return 0;
}

//This function creates a file from a given mpf_t var, naming it using n
//The purpose of this function is to provide the file through the name
char* fileCreation(mpf_t piVar, int n) { 
	static char fileName[8]; 
	snprintf(fileName, 8, "pi%d.txt", n);
	
	FILE* fp = fopen(fileName, "w");
	if (!fp) {
		perror("Failed to open file");
		exit(1);	//Exit is used in this case since it should be possible, implying something's wrong
	}

	gmp_fprintf(fp, "%.*Ff", DIGITS, piVar);	//Size is relative for early testing
	fclose(fp);

	return fileName; 
}

//The function verify takes the fileName and opens two files, one with
//the newly created pi and one that already has the answer of pi
//This was designed to be able to test lower amounts of digits
int verify(const char* fileName) {
	//Open files
	FILE* generatedFile = fopen(fileName, "r");
	FILE* referenceFile = fopen(REFERENCE_FILE, "r");

	if (generatedFile == NULL) {
		perror("Failed to open the generated file");
		fclose(referenceFile);
		return 0;	//It's implied that the generated file is bad, so fail the verification
	}

	if (referenceFile == NULL) {
		perror("Failed to open the reference file");
		fclose(generatedFile);
		exit(1);	//It's implied that the reference file is bad, so terminate program
	}

	//Dynamic Memory Allocation is necessary to prevent stack overflow for higher testing
	char* genBuffer = (char*)malloc((DIGITS + 1) * sizeof(char));
	char* refBuffer = (char*)malloc((DIGITS + 1) * sizeof(char));
	if (!genBuffer || !refBuffer) {
		perror("Failed to allocate memory");
		fclose(generatedFile);
		fclose(referenceFile);
		return 0;
	}

	//Read exactly DIGITS characters
	size_t genRead = fread(genBuffer, sizeof(char), DIGITS, generatedFile); 
	size_t refRead = fread(refBuffer, sizeof(char), DIGITS, referenceFile); 

	
	//Compare only the bytes that were actually read
	size_t minRead = genRead < refRead ? genRead : refRead; //Less than is for lower testing
	for (size_t i = 0; i < minRead; ++i) { 
		if (genBuffer[i] != refBuffer[i]) { 
			printf("Mismatch at position %zu: generated '%c', reference '%c'", i, genBuffer[i], refBuffer[i]); 
			fclose(generatedFile); 
			fclose(referenceFile); 
			return 0;
		}
	}

	//Complete verification
	printf("Verified up to position %zu", genRead);

	//Return memory
	free(genBuffer);
	free(refBuffer);
	fclose(generatedFile);
	fclose(referenceFile);

	//Verification was successful
	return 1;

}

//Expected Output
/*
This program will test the speed of certain algorithms to calculate 1 million digits of pi.
The following algorithms will be tested:
		1. Chudnovsky Algorithm
		2. Gauss Legendre Algorithm
		3. Bailey-Borwein-Plouffe (BBP) Formula
		4. Ramanujan's Series
Note: Ramanujan's Series allows for 7.75 digits per term instead of 8 digits due to failure during lower testing.


Now Testing: Chudnovsky Algorithm
Computing...    success
Execution time: 02:20           140.22000 minutes               8413.20000 seconds
Verifying...     Verified up to position 1000000         Success


Now Testing: Gauss Legendre Algorithm
Computing...    success
Execution time: 00:00            0.02120 minutes                 1.27200 seconds
Verifying...     Verified up to position 1000000         Success


Now Testing: Bailey-Borwein-Plouffe (BBP) Formula
Computing...    success
Execution time: 17:06            1025.71253 minutes              61542.75200 seconds
Verifying...     Verified up to position 1000000         Success


Now Testing: Ramanujan's Series
Computing...    success
Execution time: 02:27            147.03527 minutes               8822.11600 seconds
Verifying...     Verified up to position 1000000         Success


All tests complete, now concluding program.
*/
