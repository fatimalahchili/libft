#include "libft.h"
#include <ctype.h>
#include <locale.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>

static int passed = 0;
static int failed = 0;

static void check_number(const char *test, long expected, long got)
{
	if (expected == got)
	{
		printf("\033[32mPASS\033[0m %s | expected: %ld | got: %ld\n",
			test, expected, got);
		passed++;
	}
	else
	{
		printf("\033[1;31mFAIL\033[0m %s | expected: %ld | got: %ld\n",
			test, expected, got);
		failed++;
	}
}

static void check_text(const char *test, const char *expected, const char *got)
{
	int same;

	same = (expected == NULL && got == NULL);
	if (expected != NULL && got != NULL)
		same = (strcmp(expected, got) == 0);
	if (same)
	{
		printf("\033[32mPASS\033[0m %s", test);
		passed++;
	}
	else
	{
		printf("\033[1;31mFAIL\033[0m %s", test);
		failed++;
	}
	printf(" | expected: %s | got: %s\n",
		expected ? expected : "NULL", got ? got : "NULL");
}

static void check_bytes(const char *test, const void *expected,
	const void *got, size_t count)
{
	const unsigned char *a = expected;
	const unsigned char *b = got;
	size_t i;

	if (memcmp(a, b, count) == 0)
	{
		printf("\033[32mPASS\033[0m %s\n", test);
		passed++;
	}
	else
	{
		printf("\033[1;31mFAIL\033[0m %s\n", test);
		failed++;
	}
	printf("     expected bytes:");
	for (i = 0; i < count; i++)
		printf(" %02x", a[i]);
	printf("\n     got bytes:     ");
	for (i = 0; i < count; i++)
		printf(" %02x", b[i]);
	printf("\n");
}

static void check_position(const char *test, const char *start,
	const char *expected, const char *got)
{
	long expected_index;
	long got_index;

	expected_index = -1;
	got_index = -1;
	if (expected != NULL)
		expected_index = expected - start;
	if (got != NULL)
		got_index = got - start;
	check_number(test, expected_index, got_index);
}

static void test_characters(void)
{
	printf("\nCHARACTER FUNCTIONS (1 = yes, 0 = no)\n");
	check_number("ft_isalpha('A')", 1, !!ft_isalpha('A'));
	check_number("ft_isalpha('5')", 0, !!ft_isalpha('5'));
	check_number("ft_isdigit('5')", 1, !!ft_isdigit('5'));
	check_number("ft_isdigit('A')", 0, !!ft_isdigit('A'));
	check_number("ft_isalnum('A')", 1, !!ft_isalnum('A'));
	check_number("ft_isalnum('!')", 0, !!ft_isalnum('!'));
	check_number("ft_isascii(127)", 1, !!ft_isascii(127));
	check_number("ft_isascii(128)", 0, !!ft_isascii(128));
	check_number("ft_isprint(' ')", 1, !!ft_isprint(' '));
	check_number("ft_isprint(31)", 0, !!ft_isprint(31));
	check_number("ft_toupper('a')", toupper('a'), ft_toupper('a'));
	check_number("ft_toupper('Z')", toupper('Z'), ft_toupper('Z'));
	check_number("ft_tolower('Z')", tolower('Z'), ft_tolower('Z'));
	check_number("ft_tolower('a')", tolower('a'), ft_tolower('a'));
}

static void test_memory(void)
{
	unsigned char expected[8] = {1, 2, 3, 4, 5, 6, 7, 8};
	unsigned char got[8] = {1, 2, 3, 4, 5, 6, 7, 8};
	unsigned char source[4] = {0, 128, 255, 7};
	char expected_move[12] = "abcdef";
	char got_move[12] = "abcdef";

	printf("\nMEMORY FUNCTIONS (bytes are shown in hexadecimal)\n");
	memset(expected + 1, 0x23, 3);
	ft_memset(got + 1, 0x23, 3);
	check_bytes("ft_memset: set 3 bytes", expected, got, 8);
	bzero(expected + 2, 2);
	ft_bzero(got + 2, 2);
	check_bytes("ft_bzero: clear 2 bytes", expected, got, 8);
	memcpy(expected + 1, source, 4);
	ft_memcpy(got + 1, source, 4);
	check_bytes("ft_memcpy: copy 4 bytes", expected, got, 8);
	check_number("ft_memcpy: returns destination?", 1,
		ft_memcpy(got, source, 0) == got);
	check_number("ft_memcmp: equal buffers", 0,
		ft_memcmp(expected, got, 8));
	check_number("ft_memcmp: first buffer is greater?", 1,
		ft_memcmp(source, "\0\200\376\7", 4) > 0);
	check_position("ft_memchr: find 255", (char *)source,
		memchr(source, 255, 4), ft_memchr(source, 255, 4));
	check_position("ft_memchr: 9 not found", (char *)source,
		memchr(source, 9, 4), ft_memchr(source, 9, 4));
	memmove(expected_move + 2, expected_move, 4);
	ft_memmove(got_move + 2, got_move, 4);
	check_text("ft_memmove: overlap to the right", expected_move, got_move);
	strcpy(expected_move, "abcdef");
	strcpy(got_move, "abcdef");
	memmove(expected_move, expected_move + 2, 4);
	ft_memmove(got_move, got_move + 2, 4);
	check_text("ft_memmove: overlap to the left", expected_move, got_move);
}

static void test_strings(void)
{
	char expected[16];
	char got[16];
	const char *word = "abca";
	const char *sentence = "hello world";

	printf("\nSTRING FUNCTIONS\n");
	check_number("ft_strlen(\"\")", 0, ft_strlen(""));
	check_number("ft_strlen(\"hello\")", 5, ft_strlen("hello"));
	check_number("ft_strncmp: same text", 0, ft_strncmp("abc", "abc", 3));
	check_number("ft_strncmp: compare only 2 bytes", 0,
		ft_strncmp("abx", "aby", 2));
	check_number("ft_strncmp: abc comes before abd?", 1,
		ft_strncmp("abc", "abd", 3) < 0);
	memset(expected, 'X', 16);
	memset(got, 'X', 16);
	check_number("ft_strlcpy: copy hello with size 4, return",
		strlcpy(expected, "hello", 4), ft_strlcpy(got, "hello", 4));
	check_text("ft_strlcpy: result with size 4", expected, got);
	check_number("ft_strlcpy: size 0, return",
		strlcpy(expected, "hello", 0), ft_strlcpy(got, "hello", 0));
	strcpy(expected, "abc");
	strcpy(got, "abc");
	check_number("ft_strlcat: abc + XYZ, size 5, return",
		strlcat(expected, "XYZ", 5), ft_strlcat(got, "XYZ", 5));
	check_text("ft_strlcat: abc + XYZ, size 5, result", expected, got);
	strcpy(expected, "abc");
	strcpy(got, "abc");
	check_number("ft_strlcat: abc + XYZ, size 2, return",
		strlcat(expected, "XYZ", 2), ft_strlcat(got, "XYZ", 2));
	check_text("ft_strlcat: abc + XYZ, size 2, result", expected, got);
	check_position("ft_strchr: first 'a' in abca", word,
		strchr(word, 'a'), ft_strchr(word, 'a'));
	check_position("ft_strchr: 'x' not found", word,
		strchr(word, 'x'), ft_strchr(word, 'x'));
	check_position("ft_strrchr: last 'a' in abca", word,
		strrchr(word, 'a'), ft_strrchr(word, 'a'));
	check_position("ft_strrchr: find end of abca", word,
		strrchr(word, '\0'), ft_strrchr(word, '\0'));
	/* The project currently calls this function strnstr, not ft_strnstr. */
	check_position("strnstr: world in hello world", sentence,
		sentence + 6, strnstr(sentence, "world", 11));
	check_position("strnstr: limit 10 is too short", sentence,
		NULL, strnstr(sentence, "world", 10));
	check_position("strnstr: empty needle", sentence,
		sentence, strnstr(sentence, "", 0));
}

static void test_atoi(void)
{
	printf("\nATOI\n");
	check_number("ft_atoi(\"42\")", 42, ft_atoi("42"));
	check_number("ft_atoi(\"-42\")", -42, ft_atoi("-42"));
	check_number("ft_atoi(\"  +12abc\")", 12, ft_atoi("  +12abc"));
	check_number("ft_atoi(\"abc\")", 0, ft_atoi("abc"));
}

static void test_allocations(void)
{
	unsigned char *memory;
	unsigned char zeros[12] = {0};
	char *copy;

	printf("\nALLOCATION FUNCTIONS\n");
	memory = ft_calloc(3, 4);
	check_number("ft_calloc(3, 4): allocated? (1=yes)", 1, memory != NULL);
	if (memory != NULL)
	{
		check_bytes("ft_calloc(3, 4): all 12 bytes are zero",
			zeros, memory, 12);
		free(memory);
	}
	memory = ft_calloc(SIZE_MAX, 2);
	check_number("ft_calloc(SIZE_MAX, 2): overflow returns NULL?",
		1, memory == NULL);
	free(memory);
	memory = ft_calloc(0, -5);
	printf("INFO ft_calloc(0, 4): %s (both are allowed)\n",
		memory == NULL ? "NULL" : "freeable pointer");
	free(memory);
	copy = ft_strdup("hello");
	check_number("ft_strdup(\"hello\"): allocated? (1=yes)",
		1, copy != NULL);
	if (copy != NULL)
	{
		check_text("ft_strdup(\"hello\"): result", "hello", copy);
		free(copy);
	}
	copy = ft_strdup("");
	check_number("ft_strdup(\"\"): allocated? (1=yes)", 1, copy != NULL);
	if (copy != NULL)
	{
		check_text("ft_strdup(\"\"): result", "", copy);
		free(copy);
	}
}

int main(void)
{
	setlocale(LC_CTYPE, "C");
	printf("Each line shows the test, the expected result, and your result.\n");
	printf("For positions, -1 means NULL; 0 means the first character.\n");
	test_characters();
	test_memory();
	test_strings();
	test_atoi();
	test_allocations();
	printf("\n%d passed, %d failed\n", passed, failed);
	return (failed != 0);
}
