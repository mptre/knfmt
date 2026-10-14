struct doc;
struct parser;

int	parser_stmt_expr(struct parser *, struct doc *);
int	parser_stmt_expr_gnu(struct parser *, struct doc *, unsigned int);
