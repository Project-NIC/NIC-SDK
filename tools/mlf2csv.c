/* NIC-SDK — MLF to CSV in C: mlf2csv OUT.csv NAME[,NAME…] FILE… — the twin of
 * tools/mlf2csv.py, the same bytes. Built with the program's glue for its profile, as mlf2mseed:
 * up to sixteen channels by their names, of one rate, in one table. A row for each sample's number
 * that any of them has: its time in UTC to the microsecond, rounded a half up, then each channel's
 * raw value as the file holds it, empty where the channel has none. The header the channels'
 * names, as muf2csv writes its own. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "mlfseries.h"

#define MAX_CHANNELS 16

/* A sample's number at num / den a second since 1970 UTC as its time, to the microsecond. */
static void utc(char *out, size_t size, int64_t index, int64_t num, int64_t den)
{
	int64_t a = index * den, sec = a / num, rem = a % num;
	if (rem < 0) {
		rem += num;
		sec--;
	}
	int64_t us = (2 * rem * 1000000 + num) / (2 * num);
	if (us == 1000000) {
		sec++;
		us = 0;
	}
	time_t t = (time_t)sec;
	struct tm tm;
	gmtime_r(&t, &tm);
	size_t k = strftime(out, size, "%Y-%m-%dT%H:%M:%S", &tm);
	snprintf(out + k, size - k, ".%06lldZ", (long long)us);
}

int main(int argc, char **argv)
{
	struct mlf_channel ch[MAX_CHANNELS];
	struct mlf_station st;
	struct mlf_sample *v[MAX_CHANNELS];
	size_t nv[MAX_CHANNELS], at[MAX_CHANNELS] = { 0 };
	const char *name[MAX_CHANNELS];
	unsigned n = 0;
	if (argc < 4) {
		fprintf(stderr, "mlf2csv OUT.csv NAME[,NAME...] FILE...\n");
		return 2;
	}
	char *names = strdup(argv[2]);
	for (char *tok = strtok(names, ","); tok; tok = strtok(NULL, ",")) {
		if (n == MAX_CHANNELS) {
			fprintf(stderr, "at most %d channels\n", MAX_CHANNELS);
			return 2;
		}
		if (mlf_series(argv + 3, argc - 3, tok, &ch[n], &st, &v[n], &nv[n]) != 0) {
			return 1;
		}
		if ((int64_t)ch[n].rate_num * ch[0].rate_den != (int64_t)ch[0].rate_num * ch[n].rate_den) {
			fprintf(stderr, "the channels named differ in rate\n");
			return 1;
		}
		name[n++] = tok;
	}
	FILE *o = fopen(argv[1], "wb");
	if (!o) {
		fprintf(stderr, "cannot write %s\n", argv[1]);
		return 1;
	}
	fputs("time", o);
	for (unsigned k = 0; k < n; k++) {
		fprintf(o, ",%s", name[k]);
	}
	fputs("\r\n", o); /* as Python's csv module */
	for (;;) {
		int64_t lo = INT64_MAX;
		for (unsigned k = 0; k < n; k++) {
			if (at[k] < nv[k] && v[k][at[k]].index < lo) {
				lo = v[k][at[k]].index;
			}
		}
		if (lo == INT64_MAX) {
			break;
		}
		char t[40];
		utc(t, sizeof(t), lo, ch[0].rate_num, ch[0].rate_den);
		fputs(t, o);
		for (unsigned k = 0; k < n; k++) {
			if (at[k] < nv[k] && v[k][at[k]].index == lo) {
				fprintf(o, ",%ld", (long)v[k][at[k]++].raw);
			} else {
				fputc(',', o);
			}
		}
		fputs("\r\n", o);
	}
	if (fclose(o) != 0) {
		fprintf(stderr, "cannot write %s\n", argv[1]);
		return 1;
	}
	for (unsigned k = 0; k < n; k++) {
		free(v[k]);
	}
	free(names);
	return 0;
}
