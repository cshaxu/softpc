#include "lib/types/scalar_interface.h"
#include "lib/storage/file_interface.h"

#ifdef NDEBUG
#error Parallel failure verification requires live assertions
#endif
#include <assert.h>
#include <stdio.h>

static lib_size dll_softpc_compat_test_write_limit;
static int dll_softpc_compat_test_flush_result;
static unsigned dll_softpc_compat_test_write_count;
static unsigned dll_softpc_compat_test_flush_count;
static lib_bool dll_softpc_compat_test_write_error;

static lib_status dll_softpc_compat_test_fake_write(lib_storage_file_writer *output,
    const void *bytes, lib_size count, lib_size *written)
{
    (void)bytes;
    assert(output == (lib_storage_file_writer *)1);
    ++dll_softpc_compat_test_write_count;
    *written = dll_softpc_compat_test_write_limit < count ? dll_softpc_compat_test_write_limit : count;
    return *written == count && !dll_softpc_compat_test_write_error ? LIB_STATUS_OK : LIB_STATUS_IO_ERROR;
}

static lib_status dll_softpc_compat_test_fake_flush(lib_storage_file_writer *output)
{
    assert(output == (lib_storage_file_writer *)1);
    ++dll_softpc_compat_test_flush_count;
    return dll_softpc_compat_test_flush_result == 0 ? LIB_STATUS_OK : LIB_STATUS_IO_ERROR;
}

#define lib_storage_file_writer_write_some dll_softpc_compat_test_fake_write
#define lib_storage_file_writer_flush dll_softpc_compat_test_fake_flush
#include "compat/parallel.c"
#undef lib_storage_file_writer_flush
#undef lib_storage_file_writer_write_some

static void dll_softpc_compat_test_check_parallel_snapshot_rejection(void)
{
    dll_softpc_compat_devices_device_parallel_host_state state = { 0 };

    state.port[0].bytes_in_buffer = 1;
    assert(!dll_softpc_compat_devices_device_snapshot_restore_parallel_host(&state));
    state.port[0].bytes_in_buffer = 0;
    state.port[0].active = 1;
    assert(!dll_softpc_compat_devices_device_snapshot_restore_parallel_host(&state));
    state.port[0].flush_threshold = 1020;
    assert(dll_softpc_compat_devices_device_snapshot_restore_parallel_host(&state));
    host_lpt_close_all();
}

int main(void)
{
    dll_softpc_compat_devices_device_parallel_host_port_state *lpt = &dll_softpc_compat_ports.port[0];
    int index;

    dll_softpc_compat_test_check_parallel_snapshot_rejection();

    for (index = 0; index < DLL_SOFTPC_COMPAT_HIGH_WATER; ++index)
        lpt->buffer[index] = (byte)index;
    dll_softpc_compat_sinks[0].output = (lib_storage_file_writer *)1;
    lpt->active = TRUE;
    lpt->bytes_in_buffer = DLL_SOFTPC_COMPAT_HIGH_WATER;
    lpt->flush_threshold = DLL_SOFTPC_COMPAT_HIGH_WATER;
    dll_softpc_compat_test_write_limit = DLL_SOFTPC_COMPAT_HIGH_WATER - 20u;
    dll_softpc_compat_test_flush_result = 0;
    dll_softpc_compat_test_write_count = 0u;

    assert(!host_print_byte(0, 0xa5u));
    assert(host_lpt_status(0) == HOST_LPT_BUSY);
    assert(dll_softpc_compat_test_write_count == 1u && lpt->bytes_in_buffer == 20);
    assert(lpt->buffer[0] == (byte)(DLL_SOFTPC_COMPAT_HIGH_WATER - 20));

    dll_softpc_compat_test_write_limit = DLL_SOFTPC_COMPAT_HIGH_WATER;
    assert(host_print_byte(0, 0xa5u));
    assert(host_lpt_status(0) == 0);
    assert(dll_softpc_compat_test_write_count == 1u && lpt->bytes_in_buffer == 21);
    for (index = 0; index < 20; ++index)
        assert(lpt->buffer[index] == (byte)(DLL_SOFTPC_COMPAT_HIGH_WATER - 20 + index));
    assert(lpt->buffer[20] == 0xa5u);
    assert(host_print_doc(0));
    assert(dll_softpc_compat_test_write_count == 2u && lpt->bytes_in_buffer == 0);

    /* Failing as the final byte reaches the threshold leaves just the tail. */
    lpt->bytes_in_buffer = DLL_SOFTPC_COMPAT_HIGH_WATER - 1;
    dll_softpc_compat_test_write_limit = DLL_SOFTPC_COMPAT_HIGH_WATER - 1u;
    assert(!host_print_byte(0, 0x5au));
    assert(host_lpt_status(0) == HOST_LPT_BUSY);
    assert(lpt->bytes_in_buffer == 1 && lpt->buffer[0] == 0x5au);
    assert(host_print_doc(0));
    assert(host_lpt_status(0) == 0 && lpt->bytes_in_buffer == 0);

    lpt->bytes_in_buffer = 1;
    dll_softpc_compat_test_write_limit = 1u;
    dll_softpc_compat_test_flush_result = EOF;
    assert(!host_print_doc(0));
    assert(lpt->bytes_in_buffer == 0);
    /* An accepted prefix remains accepted even if the stream reports error.
       Full acceptance must still reach the existing flush, never be replayed. */
    lpt->bytes_in_buffer = 1;
    dll_softpc_compat_test_flush_result = 0;
    dll_softpc_compat_test_flush_count = 0;
    dll_softpc_compat_test_write_error = LIB_TRUE;
    assert(!host_print_doc(0));
    assert(lpt->bytes_in_buffer == 0 && dll_softpc_compat_test_flush_count == 1u);
    dll_softpc_compat_sinks[0].output = NULL;
    {
        dll_softpc_compat_devices_device_parallel_host_state saved;
        assert(dll_softpc_compat_devices_device_snapshot_capture_parallel_host(&saved));
        assert(saved.port[0].buffer[0] == 0);
        saved.port[0].bytes_in_buffer = 1;
        saved.port[1].active = 1;
        saved.port[1].flush_threshold = 0;
        assert(!dll_softpc_compat_devices_device_snapshot_restore_parallel_host(&saved));
        assert(lpt->bytes_in_buffer == 0);
    }
    host_lpt_close(0);
    return 0;
}
