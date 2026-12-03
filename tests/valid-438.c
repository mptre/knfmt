/*
 * Bitfields as macro arguments, break and honor new lines.
 */

struct s {
	unsigned long	x;
	uint8_t		KS_BITFIELDS(aaaaaaaaaaaa:1, bbbbbbbbbbbbbbb:2, cccccccccccccccc:1, d:4);
	uint8_t		KS_BITFIELDS(a:1,
	    b:2, c:3);
	uint8_t		KS_BITFIELDS(a:1,   b:2,
			c:3);
};

uint8_t KS_BITFIELDS(aaaaaaaaaaaa:1, bbbbbbbbbbbbbbb:2, cccccccccccccccc:1, ddddddddd:4);
