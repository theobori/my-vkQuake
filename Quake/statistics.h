/*
 * statistics.h -- producing statistics for each singleplayer map played
 *
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or (at
 * your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 *
 * See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program; if not, write to the Free Software Foundation, Inc.,
 * 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
 */

#ifndef _STATISTICS_H_
#define _STATISTICS_H_

#include <time.h>

#define STATISTICS_VER					"1.1"
#define STATISTICS_JSON_FILENAME_PREFIX "statistics_"
#define STATISTICS_MAPS_STR_FILENAME	"maps.txt"
#define STATISTICS_MAPS_STR_ID1                                    \
	"start\ne1m1\ne1m2\ne1m3\ne1m4\n"                              \
	"e1m5\ne1m6\ne1m7\ne1m8\ne2m1\ne2m2\ne2m3\ne2m4\ne2m5\ne2m6\n" \
	"e2m7\ne3m1\ne3m2\ne3m3\ne3m4\ne3m5\ne3m6\ne3m7\ne4m1\ne4m2\n" \
	"e4m3\ne4m4\ne4m5\ne4m6\ne4m7\ne4m8\nend"

typedef struct
{
	unsigned int jump;
	unsigned int forward;
	unsigned int moveleft;
	unsigned int moveright;
	unsigned int back;
	unsigned int attack;
} statistics_inputs_counters_t;

typedef struct
{
	int							 killed_monsters;
	int							 total_monsters;
	int							 found_secrets;
	int							 total_secrets;
	char						 mapname[128];
	char						 levelname[128];
	const char					*gamename;
	float						 map_time;
	int							 current_skill;
	char						 demoname[256];
	char						 engine_name_and_ver[32];
	long int					 timestamp;
	char						 statistics_ver[4];
	qboolean					 is_finished;
	qboolean					 is_automatically_produced;
	unsigned int				 deaths;
	statistics_inputs_counters_t inputs_counters;
	qboolean					 is_shotgun_start;
} statistics_t;

typedef struct
{
	char						 demoname[256];
	statistics_inputs_counters_t inputs_counters;
	qboolean					 is_finished;
	qboolean					 is_recording_demo;
	qboolean					 is_dead; // used to avoid duplicates when incrementing the deaths counter
	unsigned int				 deaths;
	qboolean					 is_automatically_started;
	qboolean					 is_automatically_stopped;
	qboolean
		is_shotgun_start; // it means, the player only have a shotgun and no other weapons, 100 hp, 0 armors and 25 ammos. Anything else will result to false.
} statistics_current_ctx_t;

void					  CL_InitStatistics (void);
statistics_current_ctx_t *Statistics_CurrentCtx_GetPtr (void);
void					  Statistics_AutoTryStart (void);
void					  Statistics_AutoTryStop (void);
qboolean				  Statistics_IsProducing (void);
qboolean				  Statistics_Cancel (void);
qboolean				  Statistics_IsCancelOnSuicideEnabled (void);
qboolean				  Statistics_IsShotgunStart (edict_t *ent);

#endif
