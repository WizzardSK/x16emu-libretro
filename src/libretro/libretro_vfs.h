/* The frontend's VFS for the paths only it can open (libretro_vfs.c). */
#ifndef X16_LIBRETRO_VFS_H
#define X16_LIBRETRO_VFS_H
#include "libretro.h"

/* Asks the frontend for its VFS (version 3) and, where stdio can wrap it,
 * routes the content paths with a scheme ("saf://...") through it (content_fopen_hook). */
void x16_vfs_init(retro_environment_t environ_cb);

#endif
