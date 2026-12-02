/*
 * Bitfields as macro arguments.
 */

union Rex {
	uint8_t u8[1];
	struct {
		uint8_t KS_BITFIELDS(b:1, x:1, r:1, w:1, hi:4);
	};
} Rex;
