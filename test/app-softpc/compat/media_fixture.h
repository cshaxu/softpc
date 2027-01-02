#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include "lib/storage/medium_interface.h"

static unsigned app_softpc_compat_test_closes;
static int app_softpc_compat_test_fail_close;

/* Report a late CRT failure only after the real file has been consumed. */
int __real_fclose(FILE *file);
int __wrap_fclose(FILE *file)
{
    int result = __real_fclose(file);
    assert(result == 0);
    ++app_softpc_compat_test_closes;
    return app_softpc_compat_test_fail_close ? EOF : result;
}

static void app_softpc_compat_test_make_disk(const char *path)
{
    char bytes[512] = {0};
    FILE *file = fopen(path, "wb");
    assert(file && fwrite(bytes, 1, sizeof(bytes), file) == sizeof(bytes));
    assert(fclose(file) == 0);
}
