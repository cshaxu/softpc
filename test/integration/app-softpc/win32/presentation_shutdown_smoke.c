#include <windows.h>
#include <assert.h>
#include "lib/types/memory_interface.h"
#include "exe-nxvm/product_interface.h"
#include "../../../app-softpc/fixture_floppy_interface.h"

/* Real Product, Session, Presentation and Console. The test launcher owns
 * the isolated console. Supply one line at its native read boundary. */
static HANDLE integration_app_softpc_win32_test_input;
static unsigned integration_app_softpc_win32_test_reads, integration_app_softpc_win32_test_closed;
static enum { INTEGRATION_APP_SOFTPC_WIN32_TEST_EXIT, INTEGRATION_APP_SOFTPC_WIN32_TEST_READ_FAILURE,
    INTEGRATION_APP_SOFTPC_WIN32_TEST_CLOSE_FAILURE } integration_app_softpc_win32_test_case;

static BOOL WINAPI integration_app_softpc_win32_test_read(HANDLE input, void *buffer,
    DWORD count, DWORD *read, PCONSOLE_READCONSOLE_CONTROL control)
{
    (void)control;
    assert(count >= 6 && ++integration_app_softpc_win32_test_reads == 1);
    integration_app_softpc_win32_test_input = input;
    if (integration_app_softpc_win32_test_case == INTEGRATION_APP_SOFTPC_WIN32_TEST_READ_FAILURE)
        return FALSE;
    lib_memory_copy(buffer, L"exit\r\n", 6 * sizeof(WCHAR));
    *read = 6;
    return TRUE;
}

extern __typeof__(&CloseHandle) integration_app_softpc_win32_test_native_close __asm__("___real__imp__CloseHandle@4");
static BOOL WINAPI integration_app_softpc_win32_test_close(HANDLE handle)
{
    BOOL ok = integration_app_softpc_win32_test_native_close(handle);
    if (handle != integration_app_softpc_win32_test_input) return ok;
    integration_app_softpc_win32_test_input = NULL;
    assert(ok);
    ++integration_app_softpc_win32_test_closed;
    return integration_app_softpc_win32_test_case != INTEGRATION_APP_SOFTPC_WIN32_TEST_CLOSE_FAILURE;
}

__typeof__(&ReadConsoleW) integration_app_softpc_win32_test_read_import __asm__("___wrap__imp__ReadConsoleW@20") = integration_app_softpc_win32_test_read;
__typeof__(&CloseHandle) integration_app_softpc_win32_test_close_import __asm__("___wrap__imp__CloseHandle@4") = integration_app_softpc_win32_test_close;

int main(void)
{
    const char *path = "presentation-shutdown.img";
    const nxvm_backend_pair pairs[] = {
        {"softpc", "floppy_disk0", path}, {"softpc", "floppy_disk0_mode", "readonly"}
    };
    exe_nxvm_config config = {
        .request = {.argc = 1, .directory = "./", .pairs = pairs, .count = 2},
        .console_control = -1, .initial_full_screen = -1
    };

    app_softpc_test_blank_image(path, 512L);
    for (integration_app_softpc_win32_test_case = INTEGRATION_APP_SOFTPC_WIN32_TEST_EXIT;
         integration_app_softpc_win32_test_case <= INTEGRATION_APP_SOFTPC_WIN32_TEST_CLOSE_FAILURE;
         ++integration_app_softpc_win32_test_case) {
        integration_app_softpc_win32_test_reads = integration_app_softpc_win32_test_closed = 0;
        assert(exe_nxvm_product_launch(nxvm_backend_query(), &config, "fixture") ==
            (integration_app_softpc_win32_test_case == INTEGRATION_APP_SOFTPC_WIN32_TEST_EXIT ? 0 : 1));
        assert(!config.request.product && integration_app_softpc_win32_test_reads == 1 &&
            integration_app_softpc_win32_test_closed == 1);
    }
    assert(remove(path) == 0);
    return 0;
}
