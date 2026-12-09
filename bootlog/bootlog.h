/* NIC-SDK — the boot log in plain C (BOOTLOG.md): a start's record of 64 B, packed and read, and
 * the line of text it makes in BOOT.LOG. The same record in every unit; a unit gives only its
 * names — its reset register's bits, its steps, its own state. No allocation and no library
 * beyond memset. Its twin in Python: tools/bootlog.py, the same bytes. */
#ifndef BOOTLOG_H
#define BOOTLOG_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define BOOTLOG_BYTES   64u
#define BOOTLOG_KEPT    64u             /* the last 64 starts, a ring */
#define BOOTLOG_STEPS   12u
#define BOOTLOG_MS_MAX  8191u           /* a step's time: this, or more */
#define BOOTLOG_NO_TEMP (-128)

enum bootlog_result {                   /* a step's, the top 3 bits of its word */
	BOOTLOG_GOOD = 0,
	BOOTLOG_ABSENT = 1,             /* the part is not there */
	BOOTLOG_WRONG = 2,              /* it answered, wrongly */
	BOOTLOG_TIMEOUT = 3,            /* no answer in time */
	BOOTLOG_ERROR = 4,
	BOOTLOG_NOT_REACHED = 7,
};

enum bootlog_end {                      /* how the run ended */
	BOOTLOG_END_UNKNOWN = 0,        /* the power went */
	BOOTLOG_END_FAULT = 1,
	BOOTLOG_END_WATCHDOG = 2,
	BOOTLOG_END_ASSERT = 3,         /* the firmware's own stop */
	BOOTLOG_END_RESTART = 4,
	BOOTLOG_END_SWITCH = 5,         /* switched off by its switch */
	BOOTLOG_END_COMMAND = 6,        /* switched off by a command */
	BOOTLOG_END_CELL = 7,           /* the cell empty */
	BOOTLOG_END_ALONE = 8,          /* switched itself off */
	BOOTLOG_END_NOT_ON = 9,         /* woken and not switched on */
};

struct bootlog {
	uint32_t number;                /* the start's, from 1 over the unit's life */
	uint16_t reset;                 /* the processor's reset flags as read; none, a power-on */
	uint8_t pmic;                   /* the power chip's reset cause as read; 0xFF not read */
	uint8_t end;                    /* enum bootlog_end, 0–15 */
	bool confirmed, first_run;      /* the image confirmed; the firmware's first run */
	uint8_t fw[3];                  /* major, minor, patch */
	uint8_t err;                    /* the first failed step's errno; 0 none */
	uint32_t commit;                /* the firmware's commit, its first 8 hex digits; 0 not known */
	uint32_t utc;                   /* the start, s since 1970; 0 not known */
	uint16_t cell_mv;               /* the cell at the start; 0 not known */
	int8_t temp_c;                  /* the processor's; BOOTLOG_NO_TEMP not read */
	uint8_t fatal;                  /* a fatal error's reason, the system's own code; 0xFF none */
	uint16_t step[BOOTLOG_STEPS];   /* bootlog_step()'s words */
	uint16_t took_10ms;             /* the whole start; 0 the start not whole */
	uint8_t own[2];                 /* the unit's own state at the end; 0xFF none */
	uint32_t pc;                    /* a fault's address; 0 none */
	uint32_t ran_s;                 /* the run's length; 0xFFFFFFFF not known */
};

/* What a unit gives the text: its names. Any pointer may be NULL and any name empty: a bit
 * without a name is written bitN, a step without a name is left out, a value without a word is
 * written as its number, an own byte without a key is left out. */
struct bootlog_names {
	const char *const *reset;       /* 16 names, bit 0 first */
	const char *const *pmic;        /* 8 names, bit 0 first */
	const char *const *step;        /* BOOTLOG_STEPS names */
	const char *const *fatal;       /* the fatal reasons' words, from 0 */
	unsigned fatals;
	const char *own[2];             /* the keys of the unit's two bytes */
	const char *const *own_word[2]; /* their values' words, from 0 */
	unsigned own_words[2];
};

/* A new record: every step not reached, nothing known, no end. */
void bootlog_new(struct bootlog *b, uint32_t number, uint16_t reset);
/* A step's word: its result and its time, which stops at BOOTLOG_MS_MAX. */
uint16_t bootlog_step(unsigned result, uint32_t ms);
void bootlog_pack(const struct bootlog *b, uint8_t out[BOOTLOG_BYTES]);
/* 0 good, −1 the CRC fails. */
int bootlog_unpack(const uint8_t in[BOOTLOG_BYTES], struct bootlog *b);
/* The ring: where a start's record lies; the newest is the one with the highest number. */
static inline unsigned bootlog_slot(uint32_t number) { return number % BOOTLOG_KEPT; }

/* The record's line in BOOT.LOG, with its newline and a NUL after it. running: the newest
 * record, whose run is not over — its end is not written. names NULL: bits as bitN, steps as
 * sN, numbers for words, the unit's bytes as own0 and own1. Returns the line's length, or −1
 * when cap does not hold it. */
int bootlog_line(const struct bootlog *b, const struct bootlog_names *names, bool running,
		 char *out, size_t cap);

#endif
