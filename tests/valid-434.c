/*
 * GNU statement expression spanning multiple lines.
 */

int
main(void)
{
	ast_pattern_children(arm->arm.pattern, a, s, ({
		narrow_pattern(a, boolean);
	}));

	int x = ({
		int y = 1;

		y + 1;
	});

	x = foo(({
		bar(({
			baz();
		}));
	}));

	if (x)
		return ({
			foo();
			1;
		});

	return foo(({ 0; }));
}
