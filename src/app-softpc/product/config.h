#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#include "config_interface.h"

int app_get_config_path(char *path);
int app_resolve_image_path(char *path, const char *config_path);

#endif
