#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#include "config_interface.h"

int app_get_config_path(char *path);
int app_resolve_image_path(char *path, const char *config_path);
int app_resolve_paths(app_startup_config *config, const char *path);
int app_load_startup_config(const char *path, app_startup_config *config);

#endif
