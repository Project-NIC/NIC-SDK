/* NIC-SDK — the boot log in plain C: BOOTLOG.md's record and its line. bootlog.h says what each
 * call does. */
#include "bootlog.h"
#include <string.h>

static uint32_t crc32(const uint8_t *d, size_t n)       /* IEEE's, as zlib's crc32 */
{
	uint32_t c = 0xFFFFFFFFu;

	while (n--) {
		c ^= *d++;
		for (int k = 0; k < 8; k++) {
			c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1u)));
		}
	}
	return ~c;
}

static void p16(uint8_t *p, uint16_t v)
{
	p[0] = (uint8_t)v;
	p[1] = (uint8_t)(v >> 8);
}

static void p32(uint8_t *p, uint32_t v)
{
	p16(p, (uint16_t)v);
	p16(p + 2, (uint16_t)(v >> 16));
}

static uint16_t g16(const uint8_t *p)
{
	return (uint16_t)(p[0] | (uint16_t)p[1] << 8);
}

static uint32_t g32(const uint8_t *p)
{
	return g16(p) | (uint32_t)g16(p + 2) << 16;
}

void bootlog_new(struct bootlog *b, uint32_t number, uint16_t reset)
{
	memset(b, 0, sizeof(*b));
	b->number = number;
	b->reset = reset;
	b->pmic = 0xFF;
	b->temp_c = BOOTLOG_NO_TEMP;
	b->fatal = 0xFF;
	for (unsigned i = 0; i < BOOTLOG_STEPS; i++) {
		b->step[i] = bootlog_step(BOOTLOG_NOT_REACHED, 0);
	}
	b->own[0] = b->own[1] = 0xFF;
	b->ran_s = 0xFFFFFFFFu;
}

uint16_t bootlog_step(unsigned result, uint32_t ms)
{
	if (ms > BOOTLOG_MS_MAX) {
		ms = BOOTLOG_MS_MAX;
	}
	return (uint16_t)((result & 7u) << 13 | ms);
}

void bootlog_pack(const struct bootlog *b, uint8_t out[BOOTLOG_BYTES])
{
	p32(out, b->number);
	p16(out + 4, b->reset);
	out[6] = b->pmic;
	out[7] = (uint8_t)((b->end & 0x0Fu) | (b->confirmed ? 0x10u : 0u) | (b->first_run ? 0x20u : 0u));
	memcpy(out + 8, b->fw, 3);
	out[11] = b->err;
	p32(out + 12, b->commit);
	p32(out + 16, b->utc);
	p16(out + 20, b->cell_mv);
	out[22] = (uint8_t)b->temp_c;
	out[23] = b->fatal;
	for (unsigned i = 0; i < BOOTLOG_STEPS; i++) {
		p16(out + 24 + 2 * i, b->step[i]);
	}
	p16(out + 48, b->took_10ms);
	out[50] = b->own[0];
	out[51] = b->own[1];
	p32(out + 52, b->pc);
	p32(out + 56, b->ran_s);
	p32(out + 60, crc32(out, 60));
}

int bootlog_unpack(const uint8_t in[BOOTLOG_BYTES], struct bootlog *b)
{
	if (crc32(in, 60) != g32(in + 60)) {
		return -1;
	}
	b->number = g32(in);
	b->reset = g16(in + 4);
	b->pmic = in[6];
	b->end = in[7] & 0x0Fu;
	b->confirmed = (in[7] & 0x10u) != 0;
	b->first_run = (in[7] & 0x20u) != 0;
	memcpy(b->fw, in + 8, 3);
	b->err = in[11];
	b->commit = g32(in + 12);
	b->utc = g32(in + 16);
	b->cell_mv = g16(in + 20);
	b->temp_c = (int8_t)in[22];
	b->fatal = in[23];
	for (unsigned i = 0; i < BOOTLOG_STEPS; i++) {
		b->step[i] = g16(in + 24 + 2 * i);
	}
	b->took_10ms = g16(in + 48);
	b->own[0] = in[50];
	b->own[1] = in[51];
	b->pc = g32(in + 52);
	b->ran_s = g32(in + 56);
	return 0;
}

/* The line, written a character at a time into the caller's room. */
struct line {
	char *p;
	size_t cap, n;
	bool over;
};

static void ch(struct line *o, char c)
{
	if (o->n + 1 < o->cap) {
		o->p[o->n++] = c;
	} else {
		o->over = true;
	}
}

static void str(struct line *o, const char *s)
{
	while (*s) {
		ch(o, *s++);
	}
}

static void dec(struct line *o, uint32_t v, unsigned least)
{
	char t[10];
	unsigned k = 0;

	do {
		t[k++] = (char)('0' + v % 10u);
		v /= 10u;
	} while (v);
	while (least-- > k) {
		ch(o, '0');
	}
	while (k) {
		ch(o, t[--k]);
	}
}

static void hex8(struct line *o, uint32_t v, bool upper)
{
	const char *d = upper ? "0123456789ABCDEF" : "0123456789abcdef";

	for (int s = 28; s >= 0; s -= 4) {
		ch(o, d[v >> s & 0xFu]);
	}
}

static bool named(const char *const *names, unsigned i)
{
	return names && names[i] && names[i][0];
}

static void bits(struct line *o, uint32_t v, unsigned count, const char *const *names)
{
	bool first = true;

	for (unsigned i = 0; i < count; i++) {
		if (!(v >> i & 1u)) {
			continue;
		}
		if (!first) {
			ch(o, '+');
		}
		first = false;
		if (named(names, i)) {
			str(o, names[i]);
		} else {
			str(o, "bit");
			dec(o, i, 1);
		}
	}
}

/* s since 1970 as 2027-03-14T09:21:07Z: the days to a date by Howard Hinnant's civil_from_days */
static void iso(struct line *o, uint32_t t)
{
	uint32_t s = t % 86400u, z = t / 86400u + 719468u;
	uint32_t era = z / 146097u, doe = z - era * 146097u;
	uint32_t yoe = (doe - doe / 1460u + doe / 36524u - doe / 146096u) / 365u;
	uint32_t doy = doe - (365u * yoe + yoe / 4u - yoe / 100u);
	uint32_t mp = (5u * doy + 2u) / 153u;
	uint32_t d = doy - (153u * mp + 2u) / 5u + 1u;
	uint32_t m = mp < 10u ? mp + 3u : mp - 9u;
	uint32_t y = yoe + era * 400u + (m <= 2u ? 1u : 0u);

	dec(o, y, 4);
	ch(o, '-');
	dec(o, m, 2);
	ch(o, '-');
	dec(o, d, 2);
	ch(o, 'T');
	dec(o, s / 3600u, 2);
	ch(o, ':');
	dec(o, s / 60u % 60u, 2);
	ch(o, ':');
	dec(o, s % 60u, 2);
	ch(o, 'Z');
}

static void word(struct line *o, unsigned v, const char *const *words, unsigned count)
{
	if (v < count && named(words, v)) {
		str(o, words[v]);
	} else {
		dec(o, v, 1);
	}
}

int bootlog_line(const struct bootlog *b, const struct bootlog_names *n, bool running,
		 char *out, size_t cap)
{
	static const char *const result[] = { "", "absent", "wrong", "timeout", "error", "r5", "r6" };
	static const char *const end[] = { "unknown", "fault", "watchdog", "assert", "restart",
					   "switch", "command", "cell", "alone", "not_on" };
	struct line o = { out, cap, 0, cap == 0 };
	bool first = true;

	str(&o, "start=");
	dec(&o, b->number, 1);
	str(&o, " reset=");
	if (b->reset) {
		bits(&o, b->reset, 16, n ? n->reset : NULL);
	} else {
		str(&o, "power");
	}
	if (b->pmic != 0xFF && b->pmic != 0) {
		str(&o, " pmic=");
		bits(&o, b->pmic, 8, n ? n->pmic : NULL);
	}
	str(&o, " fw=");
	dec(&o, b->fw[0], 1);
	ch(&o, '.');
	dec(&o, b->fw[1], 1);
	ch(&o, '.');
	dec(&o, b->fw[2], 1);
	if (b->commit) {
		str(&o, " commit=");
		hex8(&o, b->commit, false);
	}
	if (b->confirmed || b->first_run) {
		str(&o, " image=");
		str(&o, b->confirmed ? "confirmed" : "");
		str(&o, b->confirmed && b->first_run ? "+" : "");
		str(&o, b->first_run ? "first_run" : "");
	}
	if (b->utc) {
		str(&o, " utc=");
		iso(&o, b->utc);
	}
	if (b->cell_mv) {
		str(&o, " cell=");
		dec(&o, b->cell_mv, 1);
		str(&o, "mV");
	}
	if (b->temp_c != BOOTLOG_NO_TEMP) {
		str(&o, " temp=");
		if (b->temp_c < 0) {
			ch(&o, '-');
		}
		dec(&o, (uint32_t)(b->temp_c < 0 ? -b->temp_c : b->temp_c), 1);
		ch(&o, 'C');
	}
	str(&o, " steps=");
	for (unsigned i = 0; i < BOOTLOG_STEPS; i++) {
		unsigned r = b->step[i] >> 13, ms = b->step[i] & BOOTLOG_MS_MAX;

		if (n && !named(n->step, i)) {
			continue;
		}
		if (!first) {
			ch(&o, ',');
		}
		first = false;
		if (n) {
			str(&o, n->step[i]);
		} else {
			ch(&o, 's');
			dec(&o, i, 1);
		}
		ch(&o, ':');
		if (r == BOOTLOG_NOT_REACHED) {
			ch(&o, '-');
			continue;
		}
		dec(&o, ms, 1);
		if (ms == BOOTLOG_MS_MAX) {
			ch(&o, '+');
		}
		if (r) {
			ch(&o, ':');
			str(&o, result[r]);
		}
	}
	if (b->took_10ms) {
		str(&o, " took=");
		dec(&o, b->took_10ms * 10u, 1);
		str(&o, b->took_10ms == 0xFFFFu ? "+ms" : "ms");
	}
	if (b->err) {
		str(&o, " errno=");
		dec(&o, b->err, 1);
	}
	if (!running) {
		str(&o, " end=");
		if (b->end < sizeof(end) / sizeof(end[0])) {
			str(&o, end[b->end]);
		} else {
			str(&o, "end");
			dec(&o, b->end, 1);
		}
		if (b->fatal != 0xFF) {
			str(&o, " fatal=");
			word(&o, b->fatal, n ? n->fatal : NULL, n ? n->fatals : 0);
		}
		if (b->pc) {
			str(&o, " pc=");
			hex8(&o, b->pc, true);
		}
		for (unsigned k = 0; k < 2; k++) {
			const char *key = n ? n->own[k] : (k ? "own1" : "own0");

			if (b->own[k] == 0xFF || !key || !key[0]) {
				continue;
			}
			ch(&o, ' ');
			str(&o, key);
			ch(&o, '=');
			word(&o, b->own[k], n ? n->own_word[k] : NULL, n ? n->own_words[k] : 0);
		}
		if (b->ran_s != 0xFFFFFFFFu) {
			str(&o, " ran=");
			dec(&o, b->ran_s, 1);
			ch(&o, 's');
		}
	}
	ch(&o, '\n');
	if (o.over) {
		return -1;
	}
	out[o.n] = '\0';
	return (int)o.n;
}
