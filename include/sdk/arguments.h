#ifndef SDK_ARGUMENTS_H
#define SDK_ARGUMENTS_H

/*
 * The arguments behind the last named one, as the compiler of the library lays them out. A list whose lowest bits are set
 * points into the place where a function saved its floating point registers.
 */
typedef char *ArgumentList;

#define ARGUMENT_REGISTERS 16

/* Step to the next argument of a size, which is also its alignment, and give the place behind it. */
#define ARGUMENT_STEP(list, size) \
    ((list) = (char *)(((u32)((char *)(list) + (size) - 1)) & -(size)) + (size), (char *)(list))

#define ARGUMENT_WORD(list, type) ((type *)ARGUMENT_STEP(list, 4))[-1]
#define ARGUMENT_WIDE(list, type) ((type *)ARGUMENT_STEP(list, 8))[-1]
#define ARGUMENT_REAL(list, type)                                                                             \
    ((type *)(((long)(list) & 1)                                                                              \
                  ? ((list) = (char *)((long)(list) + 7), (char *)((long)(list) - 6 - ARGUMENT_REGISTERS))    \
                  : (((long)(list) & 2)                                                                       \
                         ? ((list) = (char *)((long)(list) + 10), (char *)((long)(list) - 24 - ARGUMENT_REGISTERS)) \
                         : ARGUMENT_STEP(list, 8))))[-1]

#endif
