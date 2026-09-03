/*
 * Parenthesis around an assignment are never redundant.
 */

int
main(void)
{
	if ((c = 1))
		return 0;
	while ((c += 1))
		continue;
	return 1;
}
