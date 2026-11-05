/*
 * Copyright (c) 2023 Anton Lindqvist <anton@basename.se>
 *
 * Permission to use, copy, modify, and distribute this software for any
 * purpose with or without fee is hereby granted, provided that the above
 * copyright notice and this permission notice appear in all copies.
 *
 * THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
 * WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
 * ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
 * WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
 * ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
 * OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
 */

#ifndef LIBKS_COMPILER_H
#define LIBKS_COMPILER_H

#if !defined(__has_attribute)
#  define __has_attribute(x) 0
#endif

#define UNUSED(x) _##x __attribute__((unused))

#ifndef NDEBUG
#define NDEBUG_UNUSED(x) x
#else
#define NDEBUG_UNUSED(x) UNUSED(x)
#endif

/* _Static_assert() was introduced in C11. */
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
#  define STATIC_ASSERT(expression, message) _Static_assert(expression, message)
#else
#  define STATIC_ASSERT(expression, message)
#endif

#define countof(x)	(sizeof((x)) / sizeof((x)[0]))

#if __has_attribute(fallthrough)
#  define FALLTHROUGH	__attribute__((fallthrough))
#else
#  define FALLTHROUGH	do {} while (0) /* FALLTHROUGH */
#endif

#if defined(__clang__) || (defined(__GNUC__) && __GNUC__ > 4)
#  define UNREACHABLE __builtin_unreachable()
#else
#  define UNREACHABLE __builtin_trap()
#endif

/* Type of the given expression, without evaluating it. __auto_type appeared in GCC 4.9 and only
   names the expression once, avoiding false positives about repeated side effects in macros. */
#if defined(__clang__) ||									\
    (defined(__GNUC__) && (__GNUC__ > 4 || (__GNUC__ == 4 && __GNUC_MINOR__ >= 9)))
#  define AUTO_TYPE(expr) __auto_type
#else
#  define AUTO_TYPE(expr) __typeof__(expr)
#endif

/* _Pragma() was standardized in C99. Support for _Pragma() inside functions appeared in GCC 4.6. */
#if (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L) && 				\
    (defined(__clang__) ||									\
     (defined(__GNUC__) && (__GNUC__ > 4 || (__GNUC__ == 4 && __GNUC_MINOR__ >= 6))))
#  define PRAGMA(x) _Pragma(x)
#else
#  define PRAGMA(x)
#endif

#if !defined(NDEBUG)
#  define FP(invariant, ...) do {				\
	/* Suppress GCC warnings about always true statements	\
	   when suppressing unused warnings by taking the	\
	   address of a local variable. */			\
	PRAGMA("GCC diagnostic push")				\
	PRAGMA("GCC diagnostic ignored \"-Waddress\"")		\
	 if (!(invariant))					\
		UNREACHABLE;					\
	PRAGMA("GCC diagnostic pop")				\
} while (0)
#else
#  define FP(invariant, ...) ((void)0)
#endif

#define UNSAFE_CAST(type, ptr) __extension__ ({			\
	union {							\
		__typeof__(ptr) src;				\
		type dst;					\
	} _u = {.src = (ptr)};					\
	_u.dst;							\
})

#if defined(__clang__) && defined(__has_attribute) && __has_attribute(no_sanitize)
#  define NO_SANITIZE_ALIGNMENT no_sanitize("alignment")
#  define NO_SANITIZE_UNDEFINED no_sanitize("undefined")
#  define NO_SANITIZE_SIGNED_INTEGER_OVERFLOW \
	no_sanitize("signed-integer-overflow")
#  define NO_SANITIZE_UNSIGNED_INTEGER_OVERFLOW \
	no_sanitize("unsigned-integer-overflow")
#endif

#if defined(__GNUC__) && defined(__has_attribute) && __has_attribute(no_sanitize)
#  define NO_SANITIZE_ALIGNMENT no_sanitize("alignment")
#  define NO_SANITIZE_UNDEFINED no_sanitize("undefined")
#  define NO_SANITIZE_SIGNED_INTEGER_OVERFLOW \
	no_sanitize("signed-integer-overflow")
#endif

#if __has_attribute(alloc_size)
#  define ALLOC_SIZE(...) alloc_size(__VA_ARGS__)
#endif

#if __has_attribute(returns_nonnull)
#  define RETURNS_NONNULL returns_nonnull
#endif

#if !defined(NO_SANITIZE_ALIGNMENT)
#  define NO_SANITIZE_ALIGNMENT
#endif
#if !defined(NO_SANITIZE_UNDEFINED)
#  define NO_SANITIZE_UNDEFINED
#endif
#if !defined(NO_SANITIZE_SIGNED_INTEGER_OVERFLOW)
#  define NO_SANITIZE_SIGNED_INTEGER_OVERFLOW
#endif
#if !defined(NO_SANITIZE_UNSIGNED_INTEGER_OVERFLOW)
#  define NO_SANITIZE_UNSIGNED_INTEGER_OVERFLOW
#endif
#if !defined(ALLOC_SIZE)
#  define ALLOC_SIZE(...)
#endif
#if !defined(RETURNS_NONNULL)
#  define RETURNS_NONNULL
#endif

/* Note, internal predicate intentionally not documented. */
#if defined(__clang__) || (defined(__GNUC__) && __GNUC__ > 4)
#  define KS_HAVE_SANE_ASSEMBLER
#endif

#endif /* !LIBKS_COMPILER_H */
