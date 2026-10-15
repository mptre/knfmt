/*
 * Ruler alignment regression, columns only aligned by coincidence must not be
 * aligned.
 */

struct s x[] = {
	{ f(a, bb, c),
	  g(aa, b, c) },
};
