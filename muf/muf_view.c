/* NIC-SDK — MUF's reader for a page (muf_view.h): the head through muf_read.c, the window's range
 * found by a binary search of the index blocks, its blocks read in order from there. */
#include <math.h>
#include <string.h>
#include "muf_view.h"

#define RANGE 200u                      /* the numbered blocks an index lists (MUF.md, A.5) */
#define DATA 28u                        /* a block's steps begin at its byte 28 */

static struct muf_reader r;
static struct muf_block b;
static uint32_t pos, stop, length, heads, reads;
static double lo[VIEW_VALUES][VIEW_COLS], hi[VIEW_VALUES][VIEW_COLS];

static uint32_t g32(const uint8_t *p)
{
	return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

static int next_block(void *ctx, uint8_t block[MUF_BLOCK])
{
	(void)ctx;
	if (pos >= stop) {
		return 1;
	}
	reads++;
	return view_read(pos++, block);
}

int view_open(uint32_t blocks)
{
	pos = 0;
	stop = length = blocks;
	if (muf_open(&r, next_block, NULL)) {
		heads = 0;
		return -1;
	}
	heads = pos;
	return (int)r.n_groups;
}

const struct muf_reader *view_reader(void) { return &r; }
double view_start_s(void) { return heads ? r.head.start_us / 1e6 : 0; }
unsigned view_heads(void) { return heads; }

static const struct muf_group *group(unsigned g) { return heads && g < r.n_groups ? &r.groups[g] : NULL; }
const char *view_name(unsigned g) { return group(g) ? r.groups[g].name : ""; }
const char *view_unit(unsigned g) { return group(g) ? r.groups[g].unit : ""; }
unsigned view_count(unsigned g) { return group(g) ? r.groups[g].count : 0; }
unsigned view_kind(unsigned g) { return group(g) ? r.groups[g].stream : 0; }

double view_rate_hz(unsigned g)
{
	int s = group(g) ? muf_stream_index(&r, r.groups[g].stream) : -1;

	return s < 0 ? 0 : r.streams[s].rate_mhz / 1000.0;
}

double *view_lo(void) { return lo[0]; }
double *view_hi(void) { return hi[0]; }
uint32_t view_blocks_read(void) { return reads; }

/* the stream's place among an index's next steps: the constants, timeless, left out */
static int slot(int s)
{
	int n = 0;

	for (int i = 0; i < s; i++) {
		n += r.streams[i].kind != 0x06;
	}
	return r.streams[s].kind == 0x06 ? -1 : n;
}

/* the j-th index block, if it stands at its place: the stream's next step at its range's start */
static int index_at(uint32_t j, int sl, uint32_t *next)
{
	uint32_t number = RANGE + j * (RANGE + 1);

	pos = heads + number;
	stop = pos + 1;
	if (pos >= length || muf_next(&r, &b) || b.kind != 0x07 || b.number != number) {
		return -1;
	}
	*next = g32(b.raw + DATA + 4u * (unsigned)sl);
	return 0;
}

/* the last range whose index stands and whose start lies at or before `from` (all: from ~0) —
 * the indexes stand in order; its first block's number */
static uint32_t range_start(int sl, uint32_t from)
{
	uint32_t a = 0, z = (length > heads ? (length - heads) / (RANGE + 1) : 0) + 1, start = 0, next;

	while (a < z) {
		uint32_t m = a + (z - a) / 2;
		if (!index_at(m, sl, &next) && next <= from) {
			start = m * (RANGE + 1);
			a = m + 1;
		} else {
			z = m;
		}
	}
	return start;
}

uint32_t view_steps(unsigned g)
{
	const struct muf_group *gp = group(g);
	int s = gp ? muf_stream_index(&r, gp->stream) : -1, sl = s < 0 ? -1 : slot(s);
	uint32_t n = 0;

	if (sl < 0) {
		return 0;
	}
	reads = 0;
	pos = heads + range_start(sl, UINT32_MAX);
	stop = length;
	while (!muf_next(&r, &b) && b.kind != 0x03) {
		if (b.kind == gp->stream && b.first_step + b.steps > n) {
			n = b.first_step + b.steps;
		}
	}
	return n;
}

int view_envelopes(unsigned g, unsigned k, unsigned n, uint32_t from, uint32_t to, unsigned cols)
{
	const struct muf_group *gp = group(g);
	int s = gp ? muf_stream_index(&r, gp->stream) : -1, sl = s < 0 ? -1 : slot(s);
	int drawn = 0;

	if (sl < 0 || !n || n > VIEW_VALUES || k + n > gp->count || !cols || cols > VIEW_COLS ||
	    to <= from) {
		return -1;
	}
	for (unsigned i = 0; i < n; i++) {
		for (unsigned c = 0; c < cols; c++) {
			lo[i][c] = hi[i][c] = NAN;
		}
	}
	reads = 0;
	pos = heads + range_start(sl, from);
	stop = length;
	while (!muf_next(&r, &b) && b.kind != 0x03) {
		if (b.kind != gp->stream || !b.steps || b.first_step + b.steps <= from) {
			continue;
		}
		if (b.first_step >= to) {
			break;
		}
		for (unsigned i = 0; i < b.steps; i++) {
			uint32_t at = b.first_step + i;
			if (at < from || at >= to) {
				continue;
			}
			const uint8_t *step = b.raw + DATA + i * r.streams[s].step_bytes;
			unsigned c = (unsigned)((uint64_t)(at - from) * cols / (to - from)), had = 0;
			for (unsigned j = 0; j < n; j++) {
				double v = muf_raw(&r, gp, step, k + j);
				if (muf_missing(gp, v)) {
					continue;
				}
				if (isnan(lo[j][c]) || v < lo[j][c]) {
					lo[j][c] = v;
				}
				if (isnan(hi[j][c]) || v > hi[j][c]) {
					hi[j][c] = v;
				}
				had = 1;
			}
			drawn += had;
		}
	}
	/* the columns stand raw: made physical, and turned round by a scale below zero */
	for (unsigned i = 0; i < n; i++) {
		for (unsigned c = 0; c < cols; c++) {
			double a = muf_scaled(gp, lo[i][c]), z = muf_scaled(gp, hi[i][c]);
			lo[i][c] = gp->mantissa < 0 ? z : a;
			hi[i][c] = gp->mantissa < 0 ? a : z;
		}
	}
	return drawn;
}

int view_envelope(unsigned g, unsigned k, uint32_t from, uint32_t to, unsigned cols)
{
	return view_envelopes(g, k, 1, from, to, cols);
}
