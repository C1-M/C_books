#define _CRT_SECURE_NO_WARNINGS
#include "text.h"

void StackInit(Stack * s) {
	assert(s);

	s->arr = (STDataType*) malloc(4 * sizeof (STDataType));
	if ( NULL == s->arr) {
		printf ( "StackInit: …Í«Îø’º‰ ß∞‹!!!\n" );
		exit (-1);
	}




