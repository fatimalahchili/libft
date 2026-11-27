#include "libft.h"
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <locale.h>

static void print_bytes(unsigned char *original, unsigned char *mine, size_t n)
{
	size_t i;

	printf("  original: ");
	i = 0;
	while (i < n)
		printf("%u ", original[i++]);
	printf("\n  mine:     ");
	i = 0;
	while (i < n)
		printf("%u ", mine[i++]);
	printf("\n");
}

static void test_characters(void)
{
	int values[] = {-1, 0, 31, 'a', 'Z', '5', ' ', 126, 127, 128, 255};
	int i;
	int c;

	printf("\nCHARACTER FUNCTIONS (1 means true)\n");
	i = 0;
	while (i < 11)
	{
		c = values[i++];
		printf("c = %d\n", c);
		printf("  isalpha  original=%d mine=%d\n", !!isalpha(c), !!ft_isalpha(c));
		printf("  isdigit  original=%d mine=%d\n", !!isdigit(c), !!ft_isdigit(c));
		printf("  isalnum  original=%d mine=%d\n", !!isalnum(c), !!ft_isalnum(c));
		printf("  isascii  original=%d mine=%d\n", !!isascii(c), !!ft_isascii(c));
		printf("  isprint  original=%d mine=%d\n", !!isprint(c), !!ft_isprint(c));
		printf("  toupper  original=%d mine=%d\n", toupper(c), ft_toupper(c));
		printf("  tolower  original=%d mine=%d\n", tolower(c), ft_tolower(c));
	}
}

static void test_memory(void)
{
	unsigned char original[6] = {1, 2, 3, 4, 5, 6};
	unsigned char mine[6] = {1, 2, 3, 4, 5, 6};
	unsigned char src[4] = {0, 128, 255, 7};

	printf("\nMEMSET: set 3 bytes to 0x123\n");
	memset(original + 1, 0x123, 3);
	ft_memset(mine + 1, 0x123, 3);
	print_bytes(original, mine, 6);
	printf("n=0 return is dest: original=%d mine=%d\n",
		memset(original, 7, 0) == original,
		ft_memset(mine, 7, 0) == mine);
	print_bytes(original, mine, 6);

	printf("\nBZERO: zero 3 bytes\n");
	bzero(original + 2, 3);
	ft_bzero(mine + 2, 3);
	print_bytes(original, mine, 6);
	bzero(original, 0);
	ft_bzero(mine, 0);
	printf("after n=0:\n");
	print_bytes(original, mine, 6);

	printf("\nMEMCPY: copy 4 bytes, including 0, 128 and 255\n");
	printf("return is dest: original=%d mine=%d\n",
		memcpy(original + 1, src, 4) == original + 1,
		ft_memcpy(mine + 1, src, 4) == mine + 1);
	print_bytes(original, mine, 6);
	memcpy(original, src, 0);
	ft_memcpy(mine, src, 0);
	printf("after n=0:\n");
	print_bytes(original, mine, 6);
}

static void test_memmove(void)
{
	char original[12] = "abcdef";
	char mine[12] = "abcdef";
	char src[] = "XYZ";

	printf("\nMEMMOVE\n");
	printf("overlap right:\n");
	printf("return is dest: original=%d mine=%d\n",
		memmove(original + 2, original, 4) == original + 2,
		ft_memmove(mine + 2, mine, 4) == mine + 2);
	printf("  original: %s\n  mine:     %s\n", original, mine);
	strcpy(original, "abcdef");
	strcpy(mine, "abcdef");
	printf("overlap left:\n");
	memmove(original, original + 2, 4);
	ft_memmove(mine, mine + 2, 4);
	printf("  original: %s\n  mine:     %s\n", original, mine);
	strcpy(original, "abcdef");
	strcpy(mine, "abcdef");
	printf("separate source:\n");
	memmove(original + 1, src, 3);
	ft_memmove(mine + 1, src, 3);
	printf("  original: %s\n  mine:     %s\n", original, mine);
	printf("same pointer, then n=0:\n");
	memmove(original, original, 6);
	ft_memmove(mine, mine, 6);
	memmove(original, src, 0);
	ft_memmove(mine, src, 0);
	printf("  original: %s\n  mine:     %s\n", original, mine);
	printf("move 1 byte:\n");
	memmove(original + 5, src, 1);
	ft_memmove(mine + 5, src, 1);
	printf("  original: %s\n  mine:     %s\n", original, mine);
}

static void test_memcmp(void)
{
	unsigned char a[4] = {0, 128, 255, 9};
	unsigned char b[4] = {0, 128, 254, 9};

	printf("\nMEMCMP (compare negative, zero, or positive)\n");
	printf("equal:   original=%d mine=%d\n", memcmp(a, a, 4), ft_memcmp(a, a, 4));
	printf("n=0:     original=%d mine=%d\n", memcmp(a, b, 0), ft_memcmp(a, b, 0));
	printf("first 2: original=%d mine=%d\n", memcmp(a, b, 2), ft_memcmp(a, b, 2));
	printf("a vs b:  original=%d mine=%d\n", memcmp(a, b, 4), ft_memcmp(a, b, 4));
	printf("b vs a:  original=%d mine=%d\n", memcmp(b, a, 4), ft_memcmp(b, a, 4));
}

static void test_strings(void)
{
	char original[16];
	char mine[16];
	char *p1;
	char *p2;

	printf("\nSTRLEN\n");
	printf("empty: original=%zu mine=%d\n", strlen(""), ft_strlen(""));
	printf("hello: original=%zu mine=%d\n", strlen("hello"), ft_strlen("hello"));

	printf("\nSTRNCMP (compare negative, zero, or positive)\n");
	printf("equal:   original=%d mine=%d\n", strncmp("abc", "abc", 3), ft_strncmp("abc", "abc", 3));
	printf("n=0:     original=%d mine=%d\n", strncmp("abc", "xyz", 0), ft_strncmp("abc", "xyz", 0));
	printf("prefix:  original=%d mine=%d\n", strncmp("abx", "aby", 2), ft_strncmp("abx", "aby", 2));
	printf("less:    original=%d mine=%d\n", strncmp("abc", "abd", 3), ft_strncmp("abc", "abd", 3));
	printf("greater: original=%d mine=%d\n", strncmp("a", "b", 1), ft_strncmp("a", "b", 3));
	printf("shorter: original=%d mine=%d\n", strncmp("a", "ab", 3), ft_strncmp("a", "ab", 3));
	printf("past end: original=%d mine=%d\n", strncmp("abc", "abc", 10), ft_strncmp("abc", "abc", 10));
	printf("high byte: original=%d mine=%d\n",
		strncmp("\200", "\177", 1), ft_strncmp("\200", "\177", 1));

	printf("\nSTRLCPY\n");
	memset(original, 'X', sizeof(original));
	memset(mine, 'X', sizeof(mine));
	printf("size=0 return: original=%zu mine=%zu\n",
		strlcpy(original, "hello", 0), ft_strlcpy(mine, "hello", 0));
	printf("  first byte: original=%c mine=%c\n", original[0], mine[0]);
	printf("size=1 return: original=%zu mine=%zu\n",
		strlcpy(original, "hello", 1), ft_strlcpy(mine, "hello", 1));
	printf("  first byte: original=%d mine=%d\n", original[0], mine[0]);
	printf("size=4 return: original=%zu mine=%zu\n",
		strlcpy(original, "hello", 4), ft_strlcpy(mine, "hello", 4));
	printf("  original: %s\n  mine:     %s\n", original, mine);
	printf("size=16 return: original=%zu mine=%zu\n",
		strlcpy(original, "hi", sizeof(original)),
		ft_strlcpy(mine, "hi", sizeof(mine)));
	printf("  original: %s\n  mine:     %s\n", original, mine);
	printf("empty source return: original=%zu mine=%zu\n",
		strlcpy(original, "", sizeof(original)),
		ft_strlcpy(mine, "", sizeof(mine)));
	printf("  original: '%s'\n  mine:     '%s'\n", original, mine);

	printf("\nSTRLCAT\n");
	strcpy(original, "abc");
	strcpy(mine, "abc");
	printf("size=0 return: original=%zu mine=%zu\n",
		strlcat(original, "XYZ", 0), ft_strlcat(mine, "XYZ", 0));
	printf("  original: %s\n  mine:     %s\n", original, mine);
	printf("size=5 return: original=%zu mine=%zu\n",
		strlcat(original, "XYZ", 5), ft_strlcat(mine, "XYZ", 5));
	printf("  original: %s\n  mine:     %s\n", original, mine);
	strcpy(original, "abc");
	strcpy(mine, "abc");
	printf("size=16 return: original=%zu mine=%zu\n",
		strlcat(original, "XYZ", sizeof(original)),
		ft_strlcat(mine, "XYZ", sizeof(mine)));
	printf("  original: %s\n  mine:     %s\n", original, mine);
	strcpy(original, "abc");
	strcpy(mine, "abc");
	printf("size=2 return: original=%zu mine=%zu\n",
		strlcat(original, "XYZ", 2), ft_strlcat(mine, "XYZ", 2));
	printf("  original: %s\n  mine:     %s\n", original, mine);
	strcpy(original, "abc");
	strcpy(mine, "abc");
	printf("size=3 return: original=%zu mine=%zu\n",
		strlcat(original, "XYZ", 3), ft_strlcat(mine, "XYZ", 3));
	printf("  original: %s\n  mine:     %s\n", original, mine);
	strcpy(original, "abc");
	strcpy(mine, "abc");
	printf("empty source return: original=%zu mine=%zu\n",
		strlcat(original, "", sizeof(original)),
		ft_strlcat(mine, "", sizeof(mine)));
	printf("  original: %s\n  mine:     %s\n", original, mine);

	printf("\nSTRCHR\n");
	p1 = strchr("hello", 'l');
	p2 = ft_strchr("hello", 'l');
	printf("find 'l': original=%s mine=%s\n", p1, p2);
	p1 = strchr("hello", 'x');
	p2 = ft_strchr("hello", 'x');
	printf("find 'x': original=%s mine=%s\n", p1 ? p1 : "(null)", p2 ? p2 : "(null)");
	p1 = strchr("hello", '\0');
	p2 = ft_strchr("hello", '\0');
	printf("find '\\0': original=%s mine=%s\n", p1, p2);
	p1 = strchr("", 'x');
	p2 = ft_strchr("", 'x');
	printf("empty string: original=%s mine=%s\n",
		p1 ? p1 : "(null)", p2 ? p2 : "(null)");
}

int main(void)
{
	setlocale(LC_CTYPE, "C");
	test_characters();
	test_memory();
	test_memmove();
	test_memcmp();
	test_strings();
	return (0);
}
