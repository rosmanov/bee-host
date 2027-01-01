#ifndef __BEECTL_TEST_CHECK_H__
#define __BEECTL_TEST_CHECK_H__
#include <stdio.h>

static int check_failures = 0;

#define CHECK(expr)                                                           \
  do                                                                          \
    {                                                                         \
      if (!(expr))                                                            \
        {                                                                     \
          fprintf (stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__,   \
                   #expr);                                                    \
          check_failures++;                                                   \
        }                                                                     \
    }                                                                         \
  while (0)

#define CHECK_EXIT_CODE() (check_failures == 0 ? 0 : 1)

#endif /* __BEECTL_TEST_CHECK_H__ */
