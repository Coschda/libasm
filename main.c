#include "libasm.h"

#define MAX_FAILS 100

static const char *g_failed[MAX_FAILS];
static int g_fail_count = 0;

/*
** ---------- Helpers ----------
*/

static int g_total = 0;
static int g_pass = 0;

static void print_banner(const char *title)
{
    printf("\n==================================================\n");
    printf("%s\n", title);
    printf("==================================================\n");
}

static void test_result(const char *name, int ok)
{
    g_total++;
    if (ok)
    {
        g_pass++;
        printf("[PASS] %s\n", name);
    }
    else
    {
        printf("[FAIL] %s\n", name);
        if (g_fail_count < MAX_FAILS)
            g_failed[g_fail_count++] = name;
    }
}

static int same_sign(int a, int b)
{
    if (a == 0 && b == 0)
        return 1;
    if (a < 0 && b < 0)
        return 1;
    if (a > 0 && b > 0)
        return 1;
    return 0;
}

static void fill_buffer(unsigned char *buf, size_t size, unsigned char value)
{
    size_t i = 0;
    while (i < size)
    {
        buf[i] = value;
        i++;
    }
}

/*
** ---------- strlen tests ----------
*/

static void run_strlen_test(const char *label, const char *s)
{
    size_t real = strlen(s);
    size_t mine = ft_strlen(s);

    printf("%-30s | strlen=%zu ft_strlen=%zu\n", label, real, mine);
    test_result(label, real == mine);
}

static void test_strlen(void)
{
    char long_buf[5001];
    int i;

    print_banner("ft_strlen vs strlen");

    run_strlen_test("empty string", "");
    run_strlen_test("one char", "A");
    run_strlen_test("simple", "Bonsoir je suis un str.");
    run_strlen_test("spaces", "    ");
    run_strlen_test("with newline", "abc\n");
    run_strlen_test("numbers", "1234567890");
    run_strlen_test("punctuation", "!@#$%^&*()_+");
    run_strlen_test("embedded \\0 prefix", "abc\0hidden");
    run_strlen_test("high bytes", "\200\201\202ABC");

    i = 0;
    while (i < 5000)
    {
        long_buf[i] = 'a' + (i % 26);
        i++;
    }
    long_buf[i] = '\0';
    run_strlen_test("very long string (5000)", long_buf);
}

/*
** ---------- strcmp tests ----------
*/

static void run_strcmp_test(const char *label, const char *a, const char *b)
{
    int real = strcmp(a, b);
    int mine = ft_strcmp(a, b);

    printf("%-30s | strcmp=%d ft_strcmp=%d\n", label, real, mine);
    test_result(label, same_sign(real, mine));
}

static void test_strcmp(void)
{
    print_banner("ft_strcmp vs strcmp");

    run_strcmp_test("equal empty", "", "");
    run_strcmp_test("equal simple", "bonjour", "bonjour");
    run_strcmp_test("prefix shorter", "bon", "bonjour");
    run_strcmp_test("prefix longer", "bonjour", "bon");
    run_strcmp_test("different first char", "abc", "xbc");
    run_strcmp_test("different middle char", "abz", "abc");
    run_strcmp_test("different end char", "abcd", "abce");
    run_strcmp_test("case sensitive", "abc", "Abc");
    run_strcmp_test("space vs char", "abc ", "abc!");
    run_strcmp_test("empty vs text", "", "a");
    run_strcmp_test("text vs empty", "a", "");
    run_strcmp_test("high bytes", "\200", "\0");
    run_strcmp_test("unsigned-char trap", "\377", "\0");
    run_strcmp_test("42 classic", "Bonjour", "Bonsoir");
}

/*
** ---------- strcpy tests ----------
*/

static void run_strcpy_test(const char *label, const char *src)
{
    char real_dst[256];
    char my_dst[256];
    char *real_ret;
    char *my_ret;
    int ok;

    fill_buffer((unsigned char *)real_dst, sizeof(real_dst), 0xAA);
    fill_buffer((unsigned char *)my_dst, sizeof(my_dst), 0xAA);

    real_ret = strcpy(real_dst, src);
    my_ret = ft_strcpy(my_dst, src);

    ok = 1;
    if (strcmp(real_dst, my_dst) != 0)
        ok = 0;
    if (real_ret != real_dst)
        ok = 0;
    if (my_ret != my_dst)
        ok = 0;

    printf("%-30s | src=\"%s\" -> \"%s\"\n", label, src, my_dst);
    test_result(label, ok);
}

static void test_strcpy(void)
{
    print_banner("ft_strcpy vs strcpy");

    run_strcpy_test("copy empty", "");
    run_strcpy_test("copy one char", "A");
    run_strcpy_test("copy simple", "Bonsoir");
    run_strcpy_test("copy with spaces", "Hello world 42");
    run_strcpy_test("copy punctuation", "!@#$%^&*()");
    run_strcpy_test("copy high bytes", "\200\201\202XYZ");
    run_strcpy_test("copy embedded \\0 prefix", "abc\0hidden");
}

/*
** ---------- strdup tests ----------
*/

static void run_strdup_test(const char *label, const char *src)
{
    char *real_dup;
    char *my_dup;
    int ok;

    errno = 0;
    real_dup = strdup(src);
    errno = 0;
    my_dup = ft_strdup(src);

    ok = 1;
    if (!real_dup || !my_dup)
        ok = 0;
    else
    {
        if (strcmp(real_dup, my_dup) != 0)
            ok = 0;
        if (my_dup == src)
            ok = 0;
        if (real_dup == src)
            ok = 0;

        /* verify independence */
        if (my_dup[0] != '\0')
        {
            char old = my_dup[0];
            my_dup[0] = (old == 'Z') ? 'Y' : 'Z';
            if (src[0] == my_dup[0])
                ok = 0;
            my_dup[0] = old;
        }
    }

    printf("%-30s | src=\"%s\" dup=\"%s\"\n", label, src, my_dup ? my_dup : "(null)");
    test_result(label, ok);

    free(real_dup);
    free(my_dup);
}

static void test_strdup(void)
{
    char long_buf[5001];
    int i;

    print_banner("ft_strdup vs strdup");

    run_strdup_test("dup empty", "");
    run_strdup_test("dup one char", "A");
    run_strdup_test("dup simple", "Bonsoir");
    run_strdup_test("dup with spaces", "Hello world 42");
    run_strdup_test("dup punctuation", "!@#$%^&*()");
    run_strdup_test("dup high bytes", "\200\201\202XYZ");
    run_strdup_test("dup embedded \\0 prefix", "abc\0hidden");

    i = 0;
    while (i < 5000)
    {
        long_buf[i] = 'a' + (i % 26);
        i++;
    }
    long_buf[i] = '\0';
    run_strdup_test("dup very long string", long_buf);
}

/*
** ---------- write tests ----------
*/

static void test_write_success_stdout(void)
{
    const char *msg = "Hello from write test\n";
    ssize_t real_ret;
    ssize_t my_ret;
    int real_errno;
    int my_errno;

    print_banner("ft_write vs write");

    printf("Expected two identical lines below:\n");

    errno = 0;
    real_ret = write(1, msg, strlen(msg));
    real_errno = errno;

    errno = 0;
    my_ret = ft_write(1, msg, ft_strlen(msg));
    my_errno = errno;

    printf("write(stdout):      ret=%zd errno=%d\n", real_ret, real_errno);
    printf("ft_write(stdout):   ret=%zd errno=%d\n", my_ret, my_errno);

    test_result("write stdout success", (real_ret == my_ret) && (real_errno == my_errno));
}

static void test_write_success_file(void)
{
    const char *msg = "file write test\n";
    int fd1;
    int fd2;
    ssize_t real_ret;
    ssize_t my_ret;
    int ok;

    fd1 = open("real_write_test.txt", O_CREAT | O_TRUNC | O_WRONLY, 0644);
    fd2 = open("ft_write_test.txt", O_CREAT | O_TRUNC | O_WRONLY, 0644);

    if (fd1 < 0 || fd2 < 0)
    {
        test_result("write file setup", 0);
        if (fd1 >= 0)
            close(fd1);
        if (fd2 >= 0)
            close(fd2);
        return;
    }

    errno = 0;
    real_ret = write(fd1, msg, strlen(msg));
    errno = 0;
    my_ret = ft_write(fd2, msg, ft_strlen(msg));

    close(fd1);
    close(fd2);

    ok = (real_ret == my_ret);
    test_result("write file success", ok);
}

static void test_write_bad_fd(void)
{
    const char *msg = "abc";
    ssize_t real_ret;
    ssize_t my_ret;
    int real_errno;
    int my_errno;

    errno = 0;
    real_ret = write(-1, msg, 3);
    real_errno = errno;

    errno = 0;
    my_ret = ft_write(-1, msg, 3);
    my_errno = errno;

    printf("write(-1):      ret=%zd errno=%d\n", real_ret, real_errno);
    printf("ft_write(-1):   ret=%zd errno=%d\n", my_ret, my_errno);

    test_result("write bad fd", (real_ret == my_ret) && (real_errno == my_errno));
}

/*
** ---------- read tests ----------
*/

static void prepare_read_file(void)
{
    int fd;
    const char *content = "123456789\nabcdef\n";

    fd = open("read_test_file.txt", O_CREAT | O_TRUNC | O_WRONLY, 0644);
    if (fd >= 0)
    {
        write(fd, content, strlen(content));
        close(fd);
    }
}

static void test_read_success_file(void)
{
    int fd1;
    int fd2;
    char real_buf[64];
    char my_buf[64];
    ssize_t real_ret;
    ssize_t my_ret;
    int ok;

    prepare_read_file();

    fd1 = open("read_test_file.txt", O_RDONLY);
    fd2 = open("read_test_file.txt", O_RDONLY);
    if (fd1 < 0 || fd2 < 0)
    {
        test_result("read file setup", 0);
        if (fd1 >= 0)
            close(fd1);
        if (fd2 >= 0)
            close(fd2);
        return;
    }

    fill_buffer((unsigned char *)real_buf, sizeof(real_buf), 0);
    fill_buffer((unsigned char *)my_buf, sizeof(my_buf), 0);

    errno = 0;
    real_ret = read(fd1, real_buf, 5);
    errno = 0;
    my_ret = ft_read(fd2, my_buf, 5);

    close(fd1);
    close(fd2);

    ok = 1;
    if (real_ret != my_ret)
        ok = 0;
    if (memcmp(real_buf, my_buf, (real_ret > 0) ? (size_t)real_ret : 0) != 0)
        ok = 0;

    printf("read(file, 5):      ret=%zd buf=\"%.*s\"\n", real_ret, (int)real_ret, real_buf);
    printf("ft_read(file, 5):   ret=%zd buf=\"%.*s\"\n", my_ret, (int)my_ret, my_buf);

    test_result("read file success", ok);
}

static void test_read_full_then_eof(void)
{
    int fd1;
    int fd2;
    char real_buf[64];
    char my_buf[64];
    ssize_t real_ret1, real_ret2;
    ssize_t my_ret1, my_ret2;
    int ok;

    fd1 = open("read_test_file.txt", O_RDONLY);
    fd2 = open("read_test_file.txt", O_RDONLY);
    if (fd1 < 0 || fd2 < 0)
    {
        test_result("read eof setup", 0);
        if (fd1 >= 0)
            close(fd1);
        if (fd2 >= 0)
            close(fd2);
        return;
    }

    fill_buffer((unsigned char *)real_buf, sizeof(real_buf), 0);
    fill_buffer((unsigned char *)my_buf, sizeof(my_buf), 0);

    real_ret1 = read(fd1, real_buf, sizeof(real_buf));
    real_ret2 = read(fd1, real_buf, sizeof(real_buf));

    my_ret1 = ft_read(fd2, my_buf, sizeof(my_buf));
    my_ret2 = ft_read(fd2, my_buf, sizeof(my_buf));

    close(fd1);
    close(fd2);

    ok = (real_ret1 == my_ret1) && (real_ret2 == my_ret2);
    test_result("read then eof", ok);
}

static void test_read_bad_fd(void)
{
    char real_buf[8];
    char my_buf[8];
    ssize_t real_ret;
    ssize_t my_ret;
    int real_errno;
    int my_errno;

    errno = 0;
    real_ret = read(-1, real_buf, sizeof(real_buf));
    real_errno = errno;

    errno = 0;
    my_ret = ft_read(-1, my_buf, sizeof(my_buf));
    my_errno = errno;

    printf("read(-1):      ret=%zd errno=%d\n", real_ret, real_errno);
    printf("ft_read(-1):   ret=%zd errno=%d\n", my_ret, my_errno);

    test_result("read bad fd", (real_ret == my_ret) && (real_errno == my_errno));
}

static void test_read_zero_count(void)
{
    int fd1;
    int fd2;
    char real_buf[8];
    char my_buf[8];
    ssize_t real_ret;
    ssize_t my_ret;
    int ok;

    fd1 = open("read_test_file.txt", O_RDONLY);
    fd2 = open("read_test_file.txt", O_RDONLY);
    if (fd1 < 0 || fd2 < 0)
    {
        test_result("read zero count setup", 0);
        if (fd1 >= 0)
            close(fd1);
        if (fd2 >= 0)
            close(fd2);
        return;
    }

    real_buf[0] = 'X';
    my_buf[0] = 'X';

    errno = 0;
    real_ret = read(fd1, real_buf, 0);
    errno = 0;
    my_ret = ft_read(fd2, my_buf, 0);

    close(fd1);
    close(fd2);

    ok = (real_ret == my_ret) && (real_buf[0] == my_buf[0]);
    test_result("read zero count", ok);
}

/*
** ---------- main ----------
*/

int main(void)
{
    test_strlen();
    test_strcmp();
    test_strcpy();
    test_strdup();

    test_write_success_stdout();
    test_write_success_file();
    test_write_bad_fd();

    test_read_success_file();
    test_read_full_then_eof();
    test_read_bad_fd();
    test_read_zero_count();

    print_banner("SUMMARY");

    printf("Passed %d/%d tests\n", g_pass, g_total);

    if (g_fail_count == 0)
    {
        printf("All tests passed ✅\n");
    }
    else
    {
        printf("Failed %d tests ❌:\n", g_fail_count);
        for (int i = 0; i < g_fail_count; i++)
            printf("  - %s\n", g_failed[i]);
    }
}