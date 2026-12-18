// The C target's own string helpers, shared by jl_litert.c and jl_vulkan.c.
// Not in include/: nothing outside CLiteRt calls them. Each result is the
// caller's to free (jl_litert_free across the module boundary).
#ifndef JL_STRINGS_H
#define JL_STRINGS_H

// A malloc'd copy of `s`; NULL when memory is out.
char *jl_copy(const char *s);
// printf into a malloc'd string; NULL when memory is out.
char *jl_format(const char *fmt, ...) __attribute__((format(printf, 1, 2)));

#endif
