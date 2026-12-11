//Copyright (C) 2026 Simone

#ifndef VIFM__RATINGS_H__
#define VIFM__RATINGS_H__

#include <stddef.h>

#define ROT_SHIFT 13
#define STARS_TOP  7
#define STARS_DEL -1

typedef struct rating_entry_t
{
	char  *path;                   /* full path */
	int    star;                   /* star count */
	struct rating_entry_t *next;   /* next entry */
}
rating_entry_t;

extern rating_entry_t *rating_list;

rating_entry_t * get_rating_list();
int get_rating_star(char path[]);
int has_rating_star(const char path[]);
int format_rating_stars(char buf[], int len, char path[], int format);
void set_rating_star(char path[], int star);
void str_rot_crypt(char *str, int mode);
void create_rating_info(char path[], int star);
void update_rating_info_selected(int star_num);
void move_rating_info(const char src[], const char dst[]);

#endif /* VIFM__RATINGS_H__ */

/* vim: set tabstop=2 softtabstop=2 shiftwidth=2 noexpandtab cinoptions-=(0 : */
/* vim: set cinoptions+=t0 filetype=c : */
