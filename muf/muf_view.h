/* NIC-SDK — MUF's reader for a page in the browser (WebAssembly), or any caller that reads a file
 * by its blocks: the record's groups listed, and a group's value over a window drawn as an
 * oscilloscope draws it — each column of pixels its lowest and its highest value (peak detect).
 * The window is found through the index (MUF.md, A.5), so a long record is read where it is shown.
 * One record open at a time. */
#ifndef MUF_VIEW_H
#define MUF_VIEW_H
#include <stdint.h>
#include "muf_read.h"

#define VIEW_COLS 4096u
#define VIEW_VALUES 3u

/* The caller's read, given by the page (imported) or by the host: the file's block at index,
 * counted from 0. 0 read, 1 past the end, <0 an error. */
int view_read(uint32_t index, uint8_t block[MUF_BLOCK]);

/* The record opened, its length in blocks: the groups' count, <0 not a MUF record. */
int view_open(uint32_t blocks);
const struct muf_reader *view_reader(void);
double view_start_s(void);                 /* the session's start, s since 1970; 0 unknown */
unsigned view_heads(void);                 /* the head's blocks */

/* A group's name, unit, values in a step, stream kind and the stream's rate (Hz, 0 irregular). */
const char *view_name(unsigned g);
const char *view_unit(unsigned g);
unsigned view_count(unsigned g);
unsigned view_kind(unsigned g);
double view_rate_hz(unsigned g);
/* The steps of a group's stream: past the last one written — the last index read, then the blocks
 * after its range's start. */
uint32_t view_steps(unsigned g);

/* A group's k-th value over its stream's steps [from, to), in cols columns (at most VIEW_COLS):
 * view_lo()[c] and view_hi()[c] the lowest and highest physical value of the steps in column c,
 * NaN where none falls or its value is missing; one column a step gives the values themselves, as
 * doubles — a latitude kept to the millimetre. Returns the steps drawn, <0 an error. */
int view_envelope(unsigned g, unsigned k, uint32_t from, uint32_t to, unsigned cols);
/* The same for n values from the k-th, at most VIEW_VALUES, with the file read once: the i-th one's
 * columns stand at view_lo() + i × VIEW_COLS and view_hi() + i × VIEW_COLS. */
int view_envelopes(unsigned g, unsigned k, unsigned n, uint32_t from, uint32_t to, unsigned cols);
double *view_lo(void);
double *view_hi(void);
uint32_t view_blocks_read(void);           /* the blocks the last envelope read */

#endif
