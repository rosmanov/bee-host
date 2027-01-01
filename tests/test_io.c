/* Unit tests for read_browser_request() in src/io.c.
   Each case feeds a message through a pipe dup'ed over stdin. */
#include "check.h"
#include "io.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* Replaces stdin with a pipe holding `len` bytes, then returns the result of
   read_browser_request(). The write end is closed, so short input means EOF.
 */
static char *
request_from_bytes (const void *data, size_t len, uint32_t *size)
{
  int fds[2];
  int saved_stdin = dup (STDIN_FILENO);
  char *result;

  CHECK (saved_stdin != -1);
  CHECK (pipe (fds) == 0);
  CHECK (write (fds[1], data, len) == (ssize_t)len);
  close (fds[1]);
  dup2 (fds[0], STDIN_FILENO);
  close (fds[0]);

  result = read_browser_request (size);

  dup2 (saved_stdin, STDIN_FILENO);
  close (saved_stdin);
  return result;
}

static FILE *stderr_capture;
static int saved_stderr = -1;

/* Redirects stderr to a temp file until end_capture_stderr() is called. */
static void
begin_capture_stderr (void)
{
  stderr_capture = tmpfile ();
  CHECK (stderr_capture != NULL);
  fflush (stderr);
  saved_stderr = dup (STDERR_FILENO);
  dup2 (fileno (stderr_capture), STDERR_FILENO);
}

/* Restores stderr and copies what was written into `buf`. */
static void
end_capture_stderr (char *buf, size_t bufsz)
{
  size_t n;

  fflush (stderr);
  dup2 (saved_stderr, STDERR_FILENO);
  close (saved_stderr);

  rewind (stderr_capture);
  n = fread (buf, 1, bufsz - 1, stderr_capture);
  buf[n] = '\0';
  fclose (stderr_capture);
}

/* Builds "<uint32 length prefix><payload>" where the prefix is `declared`. */
static char *
request_with_prefix (uint32_t declared, const char *payload,
                     size_t payload_len, uint32_t *size)
{
  char buf[64];
  char *result;

  memcpy (buf, &declared, 4);
  memcpy (buf + 4, payload, payload_len);
  result = request_from_bytes (buf, 4 + payload_len, size);
  return result;
}

static void
test_valid_request_is_nul_terminated (void)
{
  const char payload[] = "{\"a\":1}";
  uint32_t size = 0;
  char *text = request_with_prefix (sizeof payload - 1, payload,
                                    sizeof payload - 1, &size);

  CHECK (text != NULL);
  CHECK (size == sizeof payload - 1);
  /* Regression: cJSON_Parse() treats the buffer as a C string, so it must be
     terminated. With ASan, a missing terminator is also caught by strlen(). */
  CHECK (text != NULL && strlen (text) == size);
  CHECK (text != NULL && strcmp (text, payload) == 0);
  free (text);
}

static void
test_empty_request (void)
{
  uint32_t size = 123;
  char *text = request_with_prefix (0, "", 0, &size);

  CHECK (text != NULL);
  CHECK (size == 0);
  CHECK (text != NULL && text[0] == '\0');
  free (text);
}

static void
test_truncated_body_is_rejected (void)
{
  uint32_t size = 0;
  char *text = request_with_prefix (10, "abc", 3, &size);

  CHECK (text == NULL);
}

static void
test_truncated_prefix_is_rejected (void)
{
  uint32_t size = 0;
  char *text = request_from_bytes ("\x01\x00", 2, &size);

  CHECK (text == NULL);
}

static void
check_oversized_is_rejected (uint32_t declared)
{
  char log[512];
  uint32_t size = 0;
  char *text;

  begin_capture_stderr ();
  text = request_with_prefix (declared, "", 0, &size);
  end_capture_stderr (log, sizeof log);

  CHECK (text == NULL);
  CHECK (strstr (log, "exceeds maximum allowed size") != NULL);
  free (text);
}

static void
test_oversized_request_is_rejected (void)
{
  check_oversized_is_rejected (MAX_BROWSER_REQUEST_SIZE + 1);
  check_oversized_is_rejected (UINT32_MAX);
}

int
main (void)
{
  test_valid_request_is_nul_terminated ();
  test_empty_request ();
  test_truncated_body_is_rejected ();
  test_truncated_prefix_is_rejected ();
  test_oversized_request_is_rejected ();
  return CHECK_EXIT_CODE ();
}
