/* NIC-SDK — the boot log's C on the host, for tests/test_bootlog.py, which writes names.h from
 * its own table: the records on stdin, 64 B each, a record whose CRC fails passed over.
 *   repack   each read and packed again
 *   lines    each as its line with the test's names, the last one's run not over
 *   plain    the same with no names
 *   new      a new record, number 1, packed
 *   cap      the first record's line in every room from 0 to its length: only the last holds it */
#include "bootlog.h"
#include "names.h"
#include <stdio.h>
#include <string.h>

#define MOST 4096

static struct bootlog rec[MOST];

int main(int argc, char **argv)
{
	const char *mode = argc > 1 ? argv[1] : "";
	uint8_t raw[BOOTLOG_BYTES];
	static char text[2048];
	unsigned count = 0;

	if (!strcmp(mode, "new")) {
		bootlog_new(&rec[0], 1, 0);
		bootlog_pack(&rec[0], raw);
		return fwrite(raw, 1, sizeof(raw), stdout) != sizeof(raw);
	}
	while (count < MOST && fread(raw, 1, sizeof(raw), stdin) == sizeof(raw)) {
		if (bootlog_unpack(raw, &rec[count]) == 0) {
			count++;
		}
	}
	for (unsigned i = 0; i < count; i++) {
		if (!strcmp(mode, "repack")) {
			bootlog_pack(&rec[i], raw);
			fwrite(raw, 1, sizeof(raw), stdout);
		} else if (!strcmp(mode, "lines") || !strcmp(mode, "plain")) {
			int n = bootlog_line(&rec[i], mode[0] == 'l' ? &test_names : NULL, i + 1 == count,
					     text, sizeof(text));

			if (n < 0) {
				return 2;
			}
			fwrite(text, 1, (size_t)n, stdout);
		}
	}
	if (!strcmp(mode, "cap") && count) {
		int n = bootlog_line(&rec[0], &test_names, false, text, sizeof(text));

		for (int cap = 0; cap <= n; cap++) {
			if (bootlog_line(&rec[0], &test_names, false, text, (size_t)cap) != -1) {
				return 3;
			}
		}
		if (bootlog_line(&rec[0], &test_names, false, text, (size_t)n + 1) != n) {
			return 4;
		}
		printf("%d\n", n);
	}
	return 0;
}
