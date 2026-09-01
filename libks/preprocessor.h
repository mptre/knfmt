/*
 * Copyright (c) 2026 Anton Lindqvist <anton@basename.se>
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

#ifndef LIBKS_PREPROCESSOR_H
#define LIBKS_PREPROCESSOR_H

#define KS_PASTE_(a, b)	a ## b
#define KS_PASTE(a, b)	KS_PASTE_(a, b)

/* Pasting an empty optional argument yields a comma, causing the arguments given to
   KS_OPTIONAL_PICK_ to be shifted. */
#define KS_OPTIONAL_EMPTY_		,
#define KS_OPTIONAL_PICK_(a, b, ...)	b
#define KS_OPTIONAL_(empty, optional, fallback)				\
	KS_OPTIONAL_PICK_(empty fallback, optional, 0)
#define KS_OPTIONAL(optional, fallback)					\
	KS_OPTIONAL_(KS_OPTIONAL_EMPTY_ ## optional, optional, fallback)

#endif /* !LIBKS_PREPROCESSOR_H */
