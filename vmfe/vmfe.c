/* NIC-SDK — VMFE's side in C: muf_view.c finds and draws a window, muf_read.c and mlf.c read. Here
 * is what the page asks for besides: the head's fields, the whole file gone through block by
 * block for the exports and the check, and an MLF file's parts. build.sh puts it into the page.
 * A field is asked for by a letter and comes as a double, which a page takes as it is. */
#include <stdlib.h>
#include "mlf.h"
#include "muf_view.h"

#define TAIL 256u                       /* a head with its continuations, blocks at most */

/* ---------------------------------------------------------------- MUF: what the head says */

/* The head has failed: how many of the file's last blocks are its mirror, 0 none (MUF.md §1).
 * The page then hands them over in the head's place. */
unsigned vmfe_mirror(uint32_t blocks)
{
	static uint8_t tail[TAIL * MUF_BLOCK];
	unsigned n = blocks < TAIL ? blocks : TAIL;

	for (unsigned i = 0; i < n; i++) {
		if (view_read(blocks - n + i, tail + i * MUF_BLOCK)) {
			return 0;
		}
	}
	return muf_mirror(tail, n);
}

const char *vmfe_unit_name(void) { return view_reader()->head.name; }

double vmfe_head(int what)
{
	const struct muf_reader *r = view_reader();

	switch (what) {
	case 'l': return r->head.letter;
	case 's': return r->head.session;
	case 'u': return r->head.unit;
	case 'M': return r->head.fw[0];
	case 'm': return r->head.fw[1];
	case 'p': return r->head.fw[2];
	case 't': return (double)r->head.start_us;
	case 'n': return r->n_streams;
	case 'g': return r->n_groups;
	default: return 0;
	}
}

double vmfe_stream(unsigned s, int what)
{
	const struct muf_stream *t = &view_reader()->streams[s];

	switch (what) {
	case 'k': return t->kind;
	case 'r': return t->rate_mhz;
	case 'b': return t->step_bytes;
	default: return 0;
	}
}

double vmfe_group(unsigned g, int what)
{
	const struct muf_group *p = &view_reader()->groups[g];

	switch (what) {
	case 's': return p->stream;
	case 'f': return p->first;
	case 'c': return p->count;
	case 't': return p->type;
	case 'x': return p->exp10;
	case 'm': return p->mantissa ? p->mantissa : 1;
	case 'a': return p->add;
	case 'r': return p->range;
	default: return 0;
	}
}

/* --------------------------------------------- MUF: the file gone through from its beginning */

static struct muf_reader walk;          /* a reader of its own: muf_view keeps its place */
static struct muf_block b;
static uint32_t pos, end, length;
static uint32_t whole, lost, expected, closed;
static double values[MUF_STEPS_TO - MUF_STEPS_FROM];    /* a block's values, one a byte at most */

static int next_block(void *ctx, uint8_t block[MUF_BLOCK])
{
	(void)ctx;
	return pos >= end ? 1 : view_read(pos++, block);
}

int vmfe_walk(uint32_t blocks)
{
	pos = whole = lost = expected = closed = 0;
	end = length = blocks;
	return muf_open(&walk, next_block, NULL);
}

/* The next whole block: its kind, 0 at the end. A stream's values are laid out step by step, the
 * groups in the order of their first — raw as the file holds them, or physical and a missing one
 * NaN. */
int vmfe_next(int raw)
{
	const struct muf_group *order[MUF_MAX_GROUPS];
	unsigned n = 0, at = 0;
	int s;

	if (muf_next(&walk, &b)) {
		return 0;
	}
	s = muf_stream_index(&walk, b.kind);
	for (unsigned g = 0; s >= 0 && g < walk.n_groups; g++) {
		if (walk.groups[g].stream == b.kind) {
			unsigned k = n++;
			for (; k && order[k - 1]->first > walk.groups[g].first; k--) {
				order[k] = order[k - 1];
			}
			order[k] = &walk.groups[g];
		}
	}
	for (unsigned i = 0; n && i < b.steps; i++) {
		const uint8_t *step = b.raw + MUF_STEPS_FROM + i * walk.streams[s].step_bytes;
		for (unsigned g = 0; g < n; g++) {
			for (unsigned k = 0; k < order[g]->count; k++) {
				double v = muf_raw(&walk, order[g], step, k);
				if (!raw) {
					v = muf_missing(order[g], v) ? __builtin_nan("")
								     : muf_physical(&walk, order[g], step, k);
				}
				values[at++] = v;
			}
		}
	}
	return b.kind;
}

double *vmfe_values(void) { return values; }
const uint8_t *vmfe_block(void) { return b.raw; }
uint32_t vmfe_first(void) { return b.first_step; }
uint32_t vmfe_steps(void) { return b.steps; }
uint32_t vmfe_at(void) { return pos; }

/* The next n blocks looked at for the check: how many are left. */
uint32_t vmfe_check(uint32_t n)
{
	end = length - pos > n ? pos + n : length;
	while (!muf_next(&walk, &b)) {
		whole++;
		lost += b.number > expected ? b.number - expected : 0;
		expected = b.number + 1;
		closed |= b.kind == MUF_END;
	}
	return length - pos;
}

double vmfe_checked(int what)
{
	switch (what) {
	case 'w': return whole;
	case 'd': return walk.blocks_bad;
	case 'l': return lost;          /* the numbers missing: the damaged blocks and the lost ones */
	case 'e': return closed;
	default: return 0;
	}
}

/* ----------------------------------------------------------------- MLF: the file's parts */

static mlf_reader file;
static mlf_entry entry;
static mlf_object part;
static uint8_t *image, *held;

/* The room for the whole file, which the page fills; NULL when there is no memory for it. */
uint8_t *vmfe_room(uint32_t n)
{
	free(held);
	free(image);
	held = NULL;
	return image = malloc(n);
}

/* The file opened: how many parts it lists, −1 not an MLF file. */
int vmfe_open(uint32_t n) { return mlf_reader_open(&file, image, n) ? -1 : (int)file.entries; }

/* Its own header stands, or it was read from the mirror. */
int vmfe_own_header(void)
{
	mlf_header h;

	return !mlf_header_parse(image, file.size, &h);
}

/* An entry of the list, and the part it points at, decoded: its type, 0 damaged. */
int vmfe_entry(uint32_t i) { return mlf_reader_entry(&file, i, &entry) ? 0 : entry.type; }

int vmfe_part(uint32_t i)
{
	free(held);
	return mlf_reader_object(&file, i, &held, &part) ? 0 : part.type;
}

const uint8_t *vmfe_body(void) { return part.body; }
const uint8_t *vmfe_sections(void) { return file.h.sections; }

double vmfe_mlf(int what)
{
	switch (what) {
	case 'l': return file.h.letter;         /* the header's */
	case 'q': return file.h.sequence;
	case 'f': return file.h.first_second;
	case 's': return file.h.source;
	case 'n': return file.h.sections_len;
	case 'S': return entry.second;          /* the entry's */
	case 'O': return entry.offset;
	case 'L': return entry.length;
	case 'a': return part.type == MLF_CFG ? part.from : part.first;         /* the part's */
	case 'z': return part.type == MLF_CFG ? part.from : part.last;
	case 'c': return part.codec;
	case 'b': return part.body_len;
	default: return 0;
	}
}
