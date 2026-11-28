/* Implement a reverse polish notation calculator. */
#include <stdio.h>
#include <string.h>
#include <math.h>

#define max(x,y) x >= y ? 1 : 2

typedef struct
{
	long long unsigned int numer;
	long long unsigned int denom;
	int sign;
} rpnNum_t;

enum
Sizes
{
	STACK_LENGTH = 256,
	NUMBER_SIZE = 1000,
	REGISTERS = 10
};

/* Initialize all stack elements to 0/1 */
void
initStack (rpnNum_t *stack)
{
	int i;
	
	for (i = 0; i < STACK_LENGTH; i++) {
		stack[i].numer = 0;
		stack[i].denom = 1;
		stack[i].sign = 1;
	}
}

/* Initialize all registers to 0/1 */
void
initRegisters (rpnNum_t *registers)
{
	int i;
	
	for (i = 0; i < REGISTERS; i++) {
		registers[i].numer = 0;
		registers[i].denom = 1;
		registers[i].sign = 1;
	}
}

/* Calculate the greatest common devisor for the two numbers */
long long unsigned int
calcGCD (rpnNum_t num1, rpnNum_t num2)
{
	long long unsigned int a;
	long long unsigned int b;
	long long unsigned int temp;
	long long unsigned int lcm;
	
	a = num1.denom;
	b = num2.denom;

	/* Calculate the GCD of the two denominators */
	while (b != 0) {
		temp = b;
		b = a % b;
		a = temp;
	}
	
	return a;
}	

/* Reduce the number to its simplified form where the numerator and denominator have no common factors */
void
simplify (rpnNum_t *N)
{
	long long unsigned int a;
	long long unsigned int b;
	long long unsigned int temp;
	long long unsigned int gcd;
	
	if ((N->numer == 0) || (N->numer == 1)) {
		return;
	}
	
	a = N->numer;
	b = N->denom;
	
	while (b != 0) {
		temp = b;
		b = a % b;
		a = temp;
	}
	
	if (a == 1) {
		return;
	}
	
	else {
		N->numer /= a;
		N->denom /= a;
	}
}

/* Add the two numbers at the top of the stack and store the result at the top of the stack */
void
addNums (rpnNum_t *stack, int *stackPointer)
{
	int stackPtr = *stackPointer;
	long long unsigned int sum;
	long long unsigned int lcm;
	int sumSign;
	
	lcm = calcGCD (stack[stackPtr], stack[stackPtr - 1]);
	lcm = (stack[stackPtr].denom * stack[stackPtr - 1].denom) / lcm;

	/* Set both numbers to have the common denominator */
	stack[stackPtr].numer = stack[stackPtr].numer * (lcm / stack[stackPtr].denom);
	stack[stackPtr - 1].numer = stack[stackPtr - 1].numer * (lcm / stack[stackPtr - 1].denom);		
	
	/* Now add the numerators */
	
	/* If the two numbers are the same sign then just add them and use the same sign */
	if (stack[stackPtr].sign == stack[stackPtr - 1].sign) {
		sum = stack[stackPtr].numer + stack[stackPtr - 1].numer;		
		sumSign = stack[stackPtr].sign;
	}
	
	/* Otherwise the signs are different so we need to subtract
	 * and use the sign of the bigger number */
	else {
		if (stack[stackPtr].numer >= stack[stackPtr - 1].numer) {
			sum = stack[stackPtr].numer - stack[stackPtr - 1].numer;
			sumSign = stack[stackPtr].sign;
		}

		else {
			sum = stack[stackPtr - 1].numer - stack[stackPtr].numer;
			sumSign = stack[stackPtr - 1].sign;
		}	
	}
	
	/* Clear the top of the stack and decrement the stack pointer */
	stack[stackPtr].numer = 0;
	stack[stackPtr].denom = 1;
	stack[stackPtr].sign = 1;
	stackPtr--;

	/* Now store the sum at the new top of the stack */
	stack[stackPtr].numer = sum;
	stack[stackPtr].denom = lcm;
	stack[stackPtr].sign = sumSign;
	
	if (stack[stackPtr].numer == 0) {
		stack[stackPtr].sign = 1;
	}
	
	simplify (&stack[stackPtr]);

	*stackPointer = stackPtr;
}

/* Multiply the two numbers at the top of the stack */
void
multNums (rpnNum_t *stack, int *stackPointer)
{
	long long unsigned int numProd;
	long long unsigned int denomProd;
	int prodSign;
	int stackPtr = *stackPointer;
	
	numProd = stack[stackPtr].numer * stack[stackPtr - 1].numer;
	denomProd = stack[stackPtr].denom * stack[stackPtr - 1].denom;
	prodSign = stack[stackPtr].sign * stack[stackPtr - 1].sign;

	/* Clear the top of the stack and decrement the stack pointer */
	stack[stackPtr].numer = 0;
	stack[stackPtr].denom = 1;
	stack[stackPtr].sign = 1;
	stackPtr--;

	/* Now store the product at the new top of the stack */
	stack[stackPtr].numer = numProd;
	stack[stackPtr].denom = denomProd;
	stack[stackPtr].sign = prodSign;
	
	if (stack[stackPtr].numer == 0) {
		stack[stackPtr].sign = 1;
	}
	
	simplify (&stack[stackPtr]);

	*stackPointer = stackPtr;
}

/* Divide the two numbers at the top of the stack */
void
divNums (rpnNum_t *stack, int *stackPointer)
{
	long long unsigned int numProd;
	long long unsigned int denomProd;
	int prodSign;
	int stackPtr = *stackPointer;
	
	numProd = stack[stackPtr - 1].numer * stack[stackPtr].denom;
	denomProd = stack[stackPtr - 1].denom * stack[stackPtr].numer;
	prodSign = stack[stackPtr].sign * stack[stackPtr - 1].sign;

	/* Clear the top of the stack and decrement the stack pointer */	
	stack[stackPtr].numer = 0;
	stack[stackPtr].denom = 1;
	stack[stackPtr].sign = 1;
	stackPtr--;

	/* Now store the product at the new top of the stack */
	stack[stackPtr].numer = numProd;
	stack[stackPtr].denom = denomProd;
	stack[stackPtr].sign = prodSign;
	
	if (stack[stackPtr].numer == 0) {
		stack[stackPtr].sign = 1;
	}
	
	simplify (&stack[stackPtr]);

	*stackPointer = stackPtr;
}

/* Use the number at the top of the stack as the exponent and the next number
 * as the base */
void
expNums (rpnNum_t *stack, int *stackPointer)
{
	long long unsigned int temp;
	int stackPtr;
	
	stackPtr = *stackPointer;

	/* Check if the denominator of the exponent is anything other than 1
	 * If so then print an error message and return without doing anything.
	 * This behavior matches that of bc */
	if (stack[stackPtr].denom != 1) {
		fprintf (stderr, "ERROR:  exponent must be an integer\n");
		return;
	}
	
	stack[stackPtr - 1].numer = pow (stack[stackPtr - 1].numer, stack[stackPtr].numer);
	stack[stackPtr - 1].denom = pow (stack[stackPtr - 1].denom, stack[stackPtr].numer);

	/* If the exponent is negative then invert the result */
	if (stack[stackPtr].sign == -1) {
		temp = stack[stackPtr].numer;
		stack[stackPtr].numer = stack[stackPtr].denom;
		stack[stackPtr].denom = temp;
	}
	
	stack[stackPtr].numer = 0;
	stack[stackPtr].denom = 1;
	stack[stackPtr].sign = 1;
	stackPtr--;

	*stackPointer = stackPtr;
}

/* Print the stack from top to bottom */
void
printFullStack (rpnNum_t *stack, int stackPtr)
{
	int i;

	for (i = stackPtr - 1; i >= 0; i--) {
		printf ("%g\n", stack[i].sign * (double)stack[i].numer / (double)stack[i].denom);;
	}
}

int
main ()
{
	unsigned char number[NUMBER_SIZE]; /* The number is entered as a string */
	unsigned char *indexPtr; /* Stores the returned pointer from strchr */
	int index; /* Index of the decimal point in the number */
	long long unsigned int fullNumber; /* Number after parsing from string */
	int fullNumberSign;
	rpnNum_t stack[STACK_LENGTH]; /* The stack */
	rpnNum_t registers[REGISTERS]; /* The registers */
	int regNum; /* The register being accessed */
	int stackPtr = -1; /* Holds the index to the number at the top of the stack */
	int length; /* The number of digits in the number that was just entered */
	int i; /* Loop counter */
	long long unsigned int powTen;
	
	initStack (stack);
	initRegisters (registers);

	while (number[0] != 0x71) {
		memset (number, 0x00, NUMBER_SIZE);

		/* Read the number from standard input */
		fgets (number, NUMBER_SIZE, stdin);

		/* Check if any control characters were entered */
		/* If the letter 'q' was entered then exit */
		if (number[0] == 0x71) {
			break;
		}

		/* If a '+' was entered then add the top two numbers on the stack */
		else if (number[0] == 0x2b) {
			if (stackPtr <= 0) {
				fprintf (stderr, "ERROR:  not enough numbers on the stack.\n");
			}
			else {
/*				fullNumber = stack[stackPtr - 1] + stack[stackPtr];
				stack[stackPtr] = 0x00;
				stack[stackPtr - 1] = fullNumber;
				stackPtr--; */
				addNums (stack, &stackPtr);
			}

			continue;
		}

		/* If a '-' was entered then subtract the top two numbers on the stack */
		else if (number[0] == 0x2d) {
			if (stackPtr <= 0) {
				fprintf (stderr, "ERROR:  not enough numbers on the stack.\n");
			}
			else {
/*				fullNumber = stack[stackPtr - 1] - stack[stackPtr];
				stack[stackPtr] = 0x00;
				stack[stackPtr - 1] = fullNumber;
				stackPtr--; */

				stack[stackPtr].sign *= -1;
				addNums (stack, &stackPtr);
			}

			continue;
		}

		/* If a '*' was entered then multiply the top two numbers on the stack */
		else if (number[0] == 0x2a) {
			if (stackPtr <= 0) {
				fprintf (stderr, "ERROR:  not enough numbers on the stack.\n");
			}
			else {
/*				fullNumber = stack[stackPtr - 1] * stack[stackPtr];
				stack[stackPtr] = 0x00;
				stack[stackPtr - 1] = fullNumber;
				stackPtr--; */

				multNums (stack, &stackPtr);
			}

			continue;
		}

		/* If a '/' was entered then divide the top two numbers on the stack */
		else if (number[0] == 0x2f) {
			if (stackPtr <= 0) {
				fprintf (stderr, "ERROR:  not enough numbers on the stack.\n");
			}
			else {
/*				fullNumber = stack[stackPtr - 1] / stack[stackPtr];
				stack[stackPtr] = 0x00;
				stack[stackPtr - 1] = fullNumber;
				stackPtr--; */

				divNums (stack, &stackPtr);
			}

			continue;
		}

		/* If a '^' was entered then use the second number on the stack as the base
		 * and raise it to the top number on the stack */
		else if (number[0] == 0x5e) {
			if (stackPtr <= 0) {
				fprintf (stderr, "ERROR:  not enough numbers on the stack.\n");
			}
			else {
/*				fullNumber = pow (stack[stackPtr - 1], stack[stackPtr]);
				stack[stackPtr] = 0x00;
				stack[stackPtr - 1] = fullNumber;
				stackPtr--; */

				expNums (stack, &stackPtr);
			}

			continue;
		}
#if 0
		/* If a 'l' was entered then calculate the natural log of the number
		 * at the top of the stack */
		else if (number[0] == 0x6c) {
			if (stackPtr == -1) {
				fprintf (stderr, "ERROR:  stack is empty.\n");
			}
			else {
				stack[stackPtr] = log (stack[stackPtr]);
			}
		}

		/* If a 'L' was entered then calculate the base 10 logarithm of the
		 * number at the top of the stack */
		else if (number[0] == 0x4c) {
			if (stackPtr == -1) {
				fprintf (stderr, "ERROR:  stack is empty.\n");
			}
			else {
				stack[stackPtr] = log10 (stack[stackPtr]);
			}
		}

		/* If a 'v' was entered then calculate the square root of the
		 * number at the top of the stack */
		else if (number[0] == 0x76) {
			if (stackPtr == -1) {
				fprintf (stderr, "ERROR:  stack is empty.\n");
			}
			else if (stack[stackPtr] < 0) {
				fprintf (stderr, "Square root of a negative number is undefined.\n");
			}
			else {
				stack[stackPtr] = sqrt (stack[stackPtr]);
			}

			continue;
		}

		/* If an 'e' was entered then use the number at the top of the stack
		 * as the exponent of the natural base (2.71) */
		else if (number[0] == 0x65) {
			if (stackPtr == -1) {
				fprintf (stderr, "ERROR:  stack is emtpy.\n");
			}
			else {
				stack[stackPtr] = exp (stack[stackPtr]);
			}

			continue;
		}
#endif
		/* If a 'f' was entered then print the entire stack */
		else if (number[0] == 0x66) {
			if (stackPtr == -1) {
				fprintf (stderr, "Stack is empty.\n");
			}
			else {
				printFullStack (stack, stackPtr);
			}

			continue;
		}

		/* If a 'p' was entered then print the number at the top of the stack */
		else if (number[0] == 0x70) {
			if (stackPtr == -1) {
				fprintf (stderr, "Stack is empty.\n");
			}
			else {
				printf ("%g\n", stack[stackPtr].sign * (double)stack[stackPtr].numer / (double)stack[stackPtr].denom);
			}

			continue;
		}

		/* If a 'c' was entered then clear the stack and reset the stack pointer */
		else if (number[0] == 0x63) {
			initStack (stack);
			stackPtr = -1;
			continue;
		}
#if 0
		/* If a 'P' was entered then pop the number at the top of the stack */
		else if (number[0] == 0x50) {
			stack[stackPtr] = 0x00;
			stackPtr--;
		}

		/* If 'sX' was entered then save the number at the top of the
		 * stack in register X. If another number is already saved
		 * in the register then overwrite it. */
		else if (number[0] == 0x73) {
			if (stackPtr == -1) {
				fprintf (stderr, "ERROR:  stack empty.\n");
				continue;
			}

			else {
				if (number[1] >= 0x30 && number[1] <= 0x39) {
					/* Convert the number from ascii to decimal */
					regNum = number[1] - 0x30;

					/* Pop the number from the top of the stack
					 * and store it in the register */
					registers[regNum].numer = stack[stackPtr].numer;
					registers[regNum].denom = stack[stackPrt].denom;
					registers[regNum].sign = stack[stackPrt].sign;
					
					/* Clear the top of the stack */
					stack[stackPtr].numer = 0;
					stack[stackPrt].denom = 1;
					stack[stackPrt].sign = 1;
					stackPtr--;
				}
			}

			continue;
		}

		/* if 'rX' was entered then recall the number from register X
		 * and push it to the stack. The register is then cleared. */
		else if (number[0] == 0x72) {
			regNum = number[1] - 0x30;

			if (registers[regNum] == 0x00) {
				fprintf (stderr, "Register %d is empty.\n", regNum);
			}
			else {
				stackPtr++;
				stack[stackPtr] = registers[regNum];
				registers[regNum] = 0x00;
			}

			continue;
		}

		/* If 'RX' is entered then recall the number from register X
		 * and push it to the stack. The value in the register is preserved. */
		else if (number[0] == 0x52) {
			regNum = number[1] - 0x30;

			if (registers[regNum] == 0x00) {
				fprintf (stderr, "Register %d is empty.\n", regNum);
			}
			else {
				stackPtr++;
				stack[stackPtr] = registers[regNum];
			}

			continue;
		}
#endif
		/* Remove the trailing newline from the number string.
		 * indexPtr holds the address of the first newline,
		 * which is at the end of the line */
		indexPtr = strchr (number, 0x0a);
		*indexPtr = 0x00;

		/* Parse the number from a string of bytes to double precision.
		 * Start by finding the index of the decimal point */
		indexPtr = strchr (number, 0x2e);
		
		/* Calculate the length of the number */
		length = strlen (number);

		/* If strchr returns a null pointer then the number is an integer */
		if (indexPtr == 0x00) {
			powTen = 0;
			stackPtr++;
			
			for (i = length - 1; i > 0; i--) {
				stack[stackPtr].numer += (number[i] - 0x30) * pow (10, powTen);
				powTen++;
			}
			
			/* If the first character is a number then add it as the most significant digit to the number */
			if ((number[0] >= 0x30) && (number[0] <= 0x39)) {
				stack[stackPtr].numer += (number[0] - 0x30) * pow (10, powTen);
			}
			
			/* If the first character is an underscore (negative sign) then set the sign of the number accordingly */
			else if (number[0] == 0x5F) {
				stack[stackPtr].sign = -1;
			}
			
			simplify (&stack[stackPtr]);
		}
		
		/* Otherwise we have a floating point number */
		else {
			/* Get the location of the decimal point in the number
			 * Since strchr returns a pointer to the location of the
			 * decimal point, we can do some basic pointer arithmetic
			 * to find its index */
			index = (indexPtr - number);
			
			powTen = 0;
			stackPtr++;
			
			for (i = length - 1; i > 0; i--) {
				/* Skip the decimal point if it's found */
				if (number[i] == 0x2E) {
					continue;
				}
				
				stack[stackPtr].numer += (number[i] - 0x30) * pow (10, powTen);
				
				if (i > index) {
					stack[stackPtr].denom *= 10;
				}
				
				powTen++;
			}
			
			/* If the first character is a negative sign (underscore) then set the sign accordingly */
			if (number[0] == 0x5F) {
				stack[stackPtr].sign = -1;
			}
			
			/* Otherwise if the first character is a number then add it as the most significant digit */
			else if ((number[0] >= 0x30) && (number[0] <= 0x39)) {
				stack[stackPtr].numer += (number[0] - 0x30) * pow (10, powTen);
			}
			
			simplify (&stack[stackPtr]);
		}
	}

	return 0;
}
