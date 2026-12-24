#include "lib/storage/mode_interface.h"
#include "lib/base/text_interface.h"
#include "lib/types/text_interface.h"

lib_bool lib_storage_mode_parse(const char *text, lib_bool ignore_case,
    lib_storage_medium_mode *out)
{
    static const char *const names[] = { "direct", "readonly", "overlay" };
    for (lib_size i = 0; i < sizeof(names) / sizeof(names[0]); ++i) {
        if (ignore_case ? lib_base_text_ascii_equal(text, names[i]) :
                lib_text_compare(text, names[i]) == 0) {
            *out = (lib_storage_medium_mode)i;
            return LIB_TRUE;
        }
    }
    return LIB_FALSE;
}
