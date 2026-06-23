#if defined(_WIN64) || defined(__x86_64__) || defined(__ppc64__)
#define M_64
#else
#define M_32
#endif
#define HEAP_BLOCK_SIZE 4096