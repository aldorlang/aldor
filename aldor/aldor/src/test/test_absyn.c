#include "axlobs.h"
#include "abquick.h"
#include "format.h"
#include "testlib.h"
#include "strops.h"

local void testAbSynFormat();
local void testAbSynFormatList();
local void testAbParse();
local void testExquo();
local void testAbContains();
local void testAbFlags();
local void testAbSynFormatOne(String name, String expect, AbSyn absyn);

void
absynTest()
{
	init();
	TEST(testAbSynFormat);
	TEST(testAbSynFormatList);
	TEST(testAbParse);
	TEST(testExquo);
	TEST(testAbContains);
	TEST(testAbFlags);
	fini();
}

local void
testAbSynFormat()
{
	testAbSynFormatOne("id", "x", id("x"));
	testAbSynFormatOne("id", "(Declare x T)", declare(id("x"), id("T")));
}

local void
testExquo()
{
	AbSyn ab1, ab2;
	ab1 = abqParse("5 quo 7");
	testIntEqual("isApply", AB_Apply, abTag(ab1));
	ab2 = abqParse("5 exquo 7");
	testIntEqual("isApply", AB_Apply, abTag(ab2));
}


local void
testAbSynFormatList()
{
	AbSynList l;
	Buffer b;
	String result;

	{
		l = listNil(AbSyn);
		b = bufNew();
		bufPrintf(b, "%pAbSynList", l);
		result = bufLiberate(b);
		testStringEqual("emptyList", "[]", result);
	}
	{
		l = listList(AbSyn)(1, id("x"));
		b = bufNew();
		bufPrintf(b, "+%pAbSynList+", l);
		result = bufLiberate(b);
		testStringEqual("twoitem", "+[x]+", result);
	}
	{
		l = listList(AbSyn)(2, id("x"), id("y"));
		b = bufNew();
		bufPrintf(b, "+%pAbSynList+", l);
		result = bufLiberate(b);
		testStringEqual("twoitem", "+[x, y]+", result);
	}
}

local void
testAbSynFormatOne(String name, String expect, AbSyn absyn)
{
	Buffer b = bufNew();
	int cc = bufPrintf(b, "[%pAbSyn:%pAbSyn]", absyn, absyn);
	String s = bufLiberate(b);
	String fullExpect = strlConcat("[", expect, ":", expect, "]", NULL);
	testStringEqual(name, fullExpect, s);

	testIntEqual("retlen", strlen(fullExpect), cc);
	strFree(fullExpect);
	strFree(s);
}

local void
testAbParse()
{
	AbSyn ab = abqParse("x := y");

	String s = aStrPrintf("%pAbSyn", ab);

	testStringEqual("compare strings:", s, "(Assign x y)");
}

local void
testAbContains()
{
	AbSyn ab, ab2;
	ab = abqParse("x := y");
	testTrue("1", abContains(ab, id("x")));
	testTrue("2", abContains(ab, id("y")));
	testTrue("3", abContains(ab, ab));
	testFalse("4", abContains(ab, id("z")));

	ab2 = abqParse("A has B");
	testTrue("1", abContains(ab2, id("A")));

}

local void
testAbFlags()
{
	AbSyn ab, copy;
	int i;

	ab = abNewXGenerate(sposNone, id("n"), id("e"));
	testIntEqual("new", AB_Flag_NewIter, abFlags(ab));

	copy = abCopy(ab);
	testIntEqual("copy", AB_Flag_NewIter, abFlags(copy));

	/* A node built on store memory that held a NewIter node is OldIter. */
	for (i = 0; i < 10; i++) {
		abFreeNode(abNewXGenerate(sposNone, id("n"), id("e")));
		ab = abNewEmpty(AB_Generate, 2);
		testIntEqual("empty", AB_Flag_OldIter, abFlags(ab));
	}
}
