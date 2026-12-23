// Opening the content's files. A path with a scheme ("saf://...", as
// Android's storage access hands it over) can only be opened by the frontend:
// libretro_vfs.c sets content_fopen_hook to open those through its VFS as a
// FILE the rest of the core uses as any other. Everything else is fopen.
#ifndef X16_CONTENT_FILE_H
#define X16_CONTENT_FILE_H
#include <stdio.h>
#include <string.h>

extern FILE *(*content_fopen_hook)(const char *path, const char *mode);

// Whether the path starts with a scheme and "://" (RFC 3986)
static inline int
content_path_has_scheme(const char *path)
{
	const char *p = path;
	if (!((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z'))) {
		return 0;
	}
	while ((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') || (*p >= '0' && *p <= '9') || *p == '+' || *p == '-' || *p == '.') {
		p++;
	}
	return !strncmp(p, "://", 3);
}

static inline FILE *
content_fopen(const char *path, const char *mode)
{
	if (content_fopen_hook && content_path_has_scheme(path)) {
		return content_fopen_hook(path, mode);
	}
	return fopen(path, mode);
}
#endif
