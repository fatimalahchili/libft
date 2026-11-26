#include "libft.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

static int failures;
static int checks;

static void check(int condition, const char *name)
{
	checks++;
	if (!condition)
	{
		printf("FAIL: %s\n", name);
		failures++;
	}
}

static int sign(int value)
{
	return ((value > 0) - (value < 0));
}

static void test_characters(void)
{
	int c;

	for (c = -1; c <= 255; c++)
	{
		check(!!ft_isalpha(c) == !!isalpha(c), "ft_isalpha");
		check(!!ft_isdigit(c) == !!isdigit(c), "ft_isdigit");
		check(!!ft_isalnum(c) == !!isalnum(c), "ft_isalnum");
		check(!!ft_isprint(c) == !!isprint(c), "ft_isprint");
		check(!!ft_isascii(c) == (c >= 0 && c <= 127), "ft_isascii");
	}
}

static void test_memory(void)
{
	unsigned char actual[6] = {1, 2, 3, 4, 5, 6};
	unsigned char expected[6] = {1, 2, 3, 4, 5, 6};

	check(ft_memset(actual + 1, 0x123, 3) == actual + 1,
		"ft_memset return pointer");
	memset(expected + 1, 0x123, 3);
	check(memcmp(actual, expected, 6) == 0, "ft_memset bytes");
	ft_memset(actual, 7, 0);
	check(memcmp(actual, expected, 6) == 0, "ft_memset zero length");
	ft_bzero(actual + 2, 3);
	memset(expected + 2, 0, 3);
	check(memcmp(actual, expected, 6) == 0, "ft_bzero bytes");
	ft_bzero(actual, 0);
	check(memcmp(actual, expected, 6) == 0, "ft_bzero zero length");
}

static void test_memcpy(void)
{
	unsigned char actual[6] = {1, 2, 3, 4, 5, 6};
	unsigned char expected[6] = {1, 2, 3, 4, 5, 6};
	unsigned char src[4] = {0, 0x80, 0xff, 7};

	check(ft_memcpy(actual + 1, src, 4) == actual + 1,
		"ft_memcpy return pointer");
	memcpy(expected + 1, src, 4);
	check(memcmp(actual, expected, 6) == 0, "ft_memcpy bytes and edges");
	ft_memcpy(actual, src, 0);
	check(memcmp(actual, expected, 6) == 0, "ft_memcpy zero length");
}

static void test_memmove(void)
{
	char actual[12] = "abcdef";
	char expected[12] = "abcdef";

	check(ft_memmove(actual + 2, actual, 4) == actual + 2,
		"ft_memmove return pointer");
	memmove(expected + 2, expected, 4);
	check(memcmp(actual, expected, sizeof(actual)) == 0,
		"ft_memmove overlap right");
	memcpy(actual, "abcdef", 7);
	memcpy(expected, "abcdef", 7);
	ft_memmove(actual, actual + 2, 4);
	memmove(expected, expected + 2, 4);
	check(memcmp(actual, expected, sizeof(actual)) == 0,
		"ft_memmove overlap left");
	ft_memmove(actual, actual + 1, 0);
	check(memcmp(actual, expected, sizeof(actual)) == 0,
		"ft_memmove zero length");
}

static void test_memcmp(void)
{
	unsigned char a[4] = {0, 0x80, 0xff, 9};
	unsigned char b[4] = {0, 0x80, 0xfe, 9};

	check(ft_memcmp(a, a, 4) == 0, "ft_memcmp equal");
	check(ft_memcmp(a, b, 0) == 0, "ft_memcmp zero length");
	check(ft_memcmp(a, b, 2) == 0, "ft_memcmp prefix");
	check(sign(ft_memcmp(a, b, 4)) == sign(memcmp(a, b, 4)),
		"ft_memcmp unsigned byte greater");
	check(sign(ft_memcmp(b, a, 4)) == sign(memcmp(b, a, 4)),
		"ft_memcmp unsigned byte less");
}

static void test_strings(void)
{
	char copy[16];
	char cat[16];

	check(ft_strlen("") == 0, "ft_strlen empty");
	check(ft_strlen("hello") == 5, "ft_strlen text");
	check(ft_strncmp("abc", "abc", 3) == 0, "ft_strncmp equal");
	check(ft_strncmp("abc", "xyz", 0) == 0, "ft_strncmp zero length");
	check(ft_strncmp("abx", "aby", 2) == 0, "ft_strncmp prefix");
	check(sign(ft_strncmp("abc", "abd", 3)) < 0,
		"ft_strncmp less than");
	check(sign(ft_strncmp("abd", "abc", 3)) > 0,
		"ft_strncmp greater than");
	check(sign(ft_strncmp("a", "ab", 3)) < 0,
		"ft_strncmp shorter string");
	memset(copy, 'X', sizeof(copy));
	check(ft_strlcpy(copy, "hello", 0) == 5,
		"ft_strlcpy zero size return");
	check(copy[0] == 'X', "ft_strlcpy zero size leaves buffer");
	check(ft_strlcpy(copy, "hello", 4) == 5,
		"ft_strlcpy truncation return");
	check(strcmp(copy, "hel") == 0, "ft_strlcpy truncation bytes");
	check(ft_strlcpy(copy, "hi", sizeof(copy)) == 2,
		"ft_strlcpy full copy return");
	check(strcmp(copy, "hi") == 0, "ft_strlcpy full copy bytes");
	strcpy(cat, "abc");
	check(ft_strlcat(cat, "XYZ", 0) == 3,
		"ft_strlcat zero size return");
	check(strcmp(cat, "abc") == 0, "ft_strlcat zero size leaves buffer");
	check(ft_strlcat(cat, "XYZ", 5) == 6,
		"ft_strlcat truncation return");
	check(strcmp(cat, "abcX") == 0, "ft_strlcat truncation bytes");
	strcpy(cat, "abc");
	check(ft_strlcat(cat, "XYZ", sizeof(cat)) == 6,
		"ft_strlcat full append return");
	check(strcmp(cat, "abcXYZ") == 0, "ft_strlcat full append bytes");
}

int main(void)
{
	setlocale(LC_CTYPE, "C");
	test_characters();
	test_memory();
	test_memcpy();
	test_memmove();
	test_memcmp();
	test_strings();
	printf("%d/%d checks passed\n", checks - failures, checks);
	return (failures != 0);
}
