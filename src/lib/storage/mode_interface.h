#ifndef LIB_STORAGE_MODE_INTERFACE_H
#define LIB_STORAGE_MODE_INTERFACE_H

#include "lib/types/scalar_interface.h"

typedef enum lib_storage_medium_mode {
    LIB_STORAGE_MEDIUM_DIRECT,
    LIB_STORAGE_MEDIUM_READONLY,
    LIB_STORAGE_MEDIUM_OVERLAY
} lib_storage_medium_mode;

/* Parse the canonical names only. Failure leaves the selection unchanged. */
lib_bool lib_storage_mode_parse(const char *text, lib_bool ignore_case,
    lib_storage_medium_mode *out);

#endif
