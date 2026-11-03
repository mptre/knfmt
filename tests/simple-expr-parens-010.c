/*
 * Parenthesis around a comma expression are never redundant.
 */

void
foo(void)
{
	critical_section(state, ({ (atomic_store(&thread->tp, 0), 0); }));
}
