#include "debug.h"
#include "foam_c.h"
#include "opsys.h"
#include "testlib.h"

local void testFloatSizes(void);
local void testSFloWord(void);

void
floatTestSuite()
{
	osInit();
	dbInit();
	TEST(testFloatSizes);
	TEST(testSFloWord);
	dbFini();
}

local void
testFloatSizes()
{
	fprintf(dbOut, "sizeof float: " LENGTH_FMT "\n", sizeof(SFloat));
	fprintf(dbOut, "sizeof dfloat: " LENGTH_FMT "\n", sizeof(DFloat));

	testIntEqual("float", 4, sizeof(SFloat));
	testIntEqual("float", 8, sizeof(DFloat));

}

/* Leaves non-zero bytes on the stack, where the conversions put temporaries. */
local void
fillStack(void)
{
	volatile FiWord a[64];
	int i;
	for (i = 0; i < 64; i++) a[i] = ~(FiWord) 0;
}

local FiWord
sfloToWord(FiSFlo f)
{
	FiWord w;
	fiWORD_FR_SFLO(w, f);
	return w;
}

local FiSFlo
wordToSFlo(FiWord w)
{
	FiSFlo f;
	fiSFLO_FR_WORD(f, w);
	return f;
}

local void
testSFloWord(void)
{
	FiSFlo f = 1.5;
	FiWord expected = 0, w;

	memcpy(&expected, &f, sizeof(f));

	fillStack();
	w = sfloToWord(f);
	testTrue("macro: float to word", w == expected);
	testTrue("macro: word to float", wordToSFlo(w) == f);

	fillStack();
	w = fiSFloToWord(f);
	testTrue("function: float to word", w == expected);
	testTrue("function: word to float", fiWordToSFlo(w) == f);
}


