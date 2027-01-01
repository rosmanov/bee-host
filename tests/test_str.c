/* Unit tests for src/str.c and the helpers in src/str.h. */
#include "check.h"
#include "str.h"

static void
test_ends_with (void)
{
  CHECK (ends_with ("file.txt", ".txt"));
  CHECK (ends_with ("file.txt", "file.txt"));
  CHECK (ends_with ("file.txt", ""));
  CHECK (!ends_with ("file.txt", ".md"));
  CHECK (!ends_with ("txt", "file.txt"));
  CHECK (!ends_with (NULL, ".txt"));
  CHECK (!ends_with ("file.txt", NULL));
}

static void
test_is_absolute_path (void)
{
  CHECK (!is_absolute_path (NULL, 0));
#ifdef WINDOWS
  CHECK (is_absolute_path ("C:\\tmp\\a", 9));
  CHECK (!is_absolute_path ("tmp\\a", 6));
#else
  CHECK (is_absolute_path ("/tmp/a", 7));
  CHECK (!is_absolute_path ("tmp/a", 6));
#endif
}

static void
test_path_basename (void)
{
  const char sep[] = { DIR_SEPARATOR, '\0' };
  char path[32];

  snprintf (path, sizeof path, "a%sb%sc.txt", sep, sep);
  CHECK (strcmp (path_basename (path), "c.txt") == 0);
  CHECK (strcmp (path_basename ("c.txt"), "c.txt") == 0);
}

int
main (void)
{
  test_ends_with ();
  test_is_absolute_path ();
  test_path_basename ();
  return CHECK_EXIT_CODE ();
}
