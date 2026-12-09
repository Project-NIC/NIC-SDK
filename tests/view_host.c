/* NIC-SDK — muf_view.c on the host, for tests/test_view.py: the same calls as tools/muf_view.mjs
 * makes of the WebAssembly build. `view_host FILE` lists the groups; `view_host FILE OUT g k from
 * to cols` draws a window, the counts printed and the columns' lowest, then highest, written to OUT
 * as float32. */
#include <stdio.h>
#include <stdlib.h>
#include "../muf/muf_view.h"

static FILE *f;

int view_read(uint32_t index, uint8_t block[MUF_BLOCK])
{
	if (fseek(f, (long)index * MUF_BLOCK, SEEK_SET)) {
		return -1;
	}
	return fread(block, MUF_BLOCK, 1, f) == 1 ? 0 : 1;
}

int main(int argc, char **argv)
{
	int n;

	if (argc < 2 || !(f = fopen(argv[1], "rb")) || fseek(f, 0, SEEK_END)) {
		return 1;
	}
	if ((n = view_open((uint32_t)(ftell(f) / MUF_BLOCK))) < 0) {
		return 1;
	}
	if (argc < 8) {
		printf("heads %u start %.6f\n", view_heads(), view_start_s());
		for (int g = 0; g < n; g++) {
			printf("%d %s %s %u 0x%02x %.3f %u\n", g, view_name(g), view_unit(g), view_count(g), view_kind(g),
			       view_rate_hz(g), view_steps(g));
		}
		return 0;
	}
	unsigned cols = (unsigned)atoi(argv[7]);
	int drawn = view_envelope((unsigned)atoi(argv[3]), (unsigned)atoi(argv[4]), (uint32_t)strtoul(argv[5], NULL, 10),
				  (uint32_t)strtoul(argv[6], NULL, 10), cols);
	FILE *o = fopen(argv[2], "wb");

	if (drawn < 0 || !o || fwrite(view_lo(), 4, cols, o) != cols || fwrite(view_hi(), 4, cols, o) != cols) {
		return 1;
	}
	printf("drawn %d read %u\n", drawn, view_blocks_read());
	return fclose(o) ? 1 : 0;
}
