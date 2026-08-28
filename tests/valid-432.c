/*
 * Declaration with initializer hidden behind cpp.
 */

KS_EXTERN(uint64_t (*KS_extract_and_deposit)(uint64_t, uint64_t, uint64_t) =
    KS_extract_and_deposit_default);
