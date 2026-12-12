//Copyright (C) 2026 Simone

#include <stddef.h>
#include <string.h>
#include "compat/fs_limits.h"
#include "filelist.h"
#include "ratings.h"

extern const char * local_getenv(const char envname[]);
void str_rot_crypt(char *str, int mode);
void create_rating_info(char path[], int star);
static void update_rating_star(rating_entry_t *entry, int star);
static void update_rating_info(char path[], int star);

rating_entry_t *rating_list = NULL;

rating_entry_t *
get_rating_list()
{
	return rating_list;
}

void
str_rot_crypt(char *str, int mode)
{
	if (NULL == str) {
		return;
	}

	/*************O(n^2)*****************
	for (int i = 0; i < strlen(str); i++)
	{
		str[i] += (mode != 0) ? ROT_SHIFT : -ROT_SHIFT;;
	}
	************************************/
	//O(n) time performance
	const int delta = (mode != 0) ? ROT_SHIFT : -ROT_SHIFT;
	for (char *p = str; *p != '\0'; ++p)
	{
		*p = (char)((unsigned char)(*p) + delta);
	}
}

void
create_rating_info(char path[], int star)
{
	if (star < 0 || path == NULL || path[0] == '\0')
	{
		return;
	}
  
	rating_entry_t *entry = calloc(1, sizeof(*entry));
	if (NULL == entry)
	{
		return;
	}

	entry->path = strdup(path);
	update_rating_star(entry, star);

	//add this new entry into rating list
	entry->next = rating_list;
	rating_list = entry;
}

static rating_entry_t *
search_rating_info(const char path[])
{
	if (path == NULL || path[0] == '\0')
	{
		return NULL;
	}

	for (rating_entry_t *entry = rating_list;
			entry != NULL; entry = entry->next)
	{
		if (entry->path != NULL && !strcmp(entry->path, path))
		{
			return entry;
		}
	}

	return NULL;
}

static void
update_rating_star(rating_entry_t *entry, int star)
{
	if (NULL == entry)
	{
		return;
	}

	entry->star += star;
	if (entry->star > STARS_TOP)
	{
		entry->star = STARS_TOP;
	}
	else if (entry->star <= 0)
	{
		entry->star = STARS_DEL;
	}
}

static void
update_rating_info(char path[], int star)
{
	rating_entry_t *entry = search_rating_info(path);
	if (entry == NULL)
	{
		create_rating_info(path, star);
	}
	else{
		update_rating_star(entry, star);
	}
}

void
update_rating_info_selected(int star)
{
	char path[PATH_MAX];
	dir_entry_t *entry = NULL;

	while (iter_marked_entries(curr_view, &entry))
	{
		path[0] = '\0';
		get_full_path_of(entry, sizeof(path), path);
		update_rating_info(path, star);
	}
}

void
set_rating_star(char path[], int star)
{
	rating_entry_t *entry = search_rating_info(path);
	if (entry != NULL)
	{
		entry->star = star;
	}
}

int
get_rating_star(char path[])
{
	rating_entry_t *entry = search_rating_info(path);
	if (entry == NULL)
	{
		return 0;
	}

	if (entry->star < 0) {
		return 0;
	}

	if (entry->star > STARS_TOP) {
		return STARS_TOP;
	}

	return entry->star;
}

int
format_rating_stars(char buf[], int buf_len, char path[], int format)
{
	if (buf == NULL || buf_len == 0) {
		return 0;
	}

  int star = get_rating_star(path);
	if (star <= 0)
	{
		buf[0] = '\0';
		return 0;
	}

	const char *disp = local_getenv("DISPLAY");
	const char *icon = (disp[0] != '\0') ? "" : "★";
	const size_t width = strlen(icon);

	char ratings[64];
	size_t pos = 0;

	for (int i = 0; i < star && (pos + width) < sizeof(ratings); ++i)
	{
		memcpy(ratings + pos, icon, width);
		pos += width;
	}
	ratings[pos] = '\0';

	if (format)
	{
		snprintf(buf, buf_len, "%*s%s", (STARS_TOP - star), "", ratings);
	}
	else
	{
		snprintf(buf, buf_len, "%s", ratings);
	}

	return star;
}

void
move_rating_info(const char src[], const char dst[])
{
	if ((NULL == src) || (NULL == dst))
	{
		return;
	}

	rating_entry_t *entry = search_rating_info(src);
	if (NULL == entry)
	{
		return;
	}

	free(entry->path);
	entry->path = strdup(dst);
}

int
has_rating_star(const char path[])
{
	if (!search_rating_info(path))
	{
		return 0;
	}

	return 1;
}

/* vim: set tabstop=2 softtabstop=2 shiftwidth=2 noexpandtab cinoptions-=(0 : */
/* vim: set cinoptions+=t0 filetype=c : */
