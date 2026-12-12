/* vifm
 * Copyright (C) 2001 Ken Steen.
 * Copyright (C) 2011 xaizek.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA
 */

#include "ratings_menu.h"

#include <curses.h> /* getmaxx() */

#include <stdio.h> /* snprintf() */
#include <string.h> /* strdup() strcpy() strlen() */

#include "../ratings.h"
#include "../ui/ui.h"
#include "../utils/path.h"
#include "../utils/str.h"
#include "../utils/string_array.h"
#include "menus.h"

static int execute_rating_cb(view_t *view, menu_data_t *m);
static KHandlerResponse rating_khandler(view_t *view, menu_data_t *m, const wchar_t keys[]);
static int cmp_rating_items(const void *a, const void *b);

int
show_ratings_menu(view_t *view)
{
	static menu_data_t m;
	menus_init_data(&m, view, strdup("Rating Stars -- Target"), strdup("No star ratings added"));
	m.execute_handler = &execute_rating_cb;
	m.key_handler = &rating_khandler;

	for (const rating_entry_t *entry = get_rating_list();
			entry != NULL; entry = entry->next)
	{
		if (entry->star < 0 || entry->path == NULL)
		{
			continue;
		}

		char *item = format_str("%d %s", entry->star, entry->path);
		if (item != NULL)
		{
			m.len = put_into_string_array(&m.items, m.len, item);
		}
	}

	//sort by star to show rating list
	safe_qsort(m.items, m.len, sizeof(*m.items), &cmp_rating_items);

	return menus_enter(&m, view);
}

static int
cmp_rating_items(const void *a, const void *b)
{
	const char *item_a = *(const char * const *)a;
	const char *item_b = *(const char * const *)b;

	int star_a = atoi(item_a);
	int star_b = atoi(item_b);

	if (star_a != star_b)
	{
		return (star_b > star_a) - (star_b < star_a);
	}

	const char *path_a = strchr(item_a, ' ');
	const char *path_b = strchr(item_b, ' ');

	return strcasecmp(path_a + 1, path_b + 1);
}

/* Callback that is called when menu item is selected. 
	 Should return non-zero to stay in menu mode. */
static int
execute_rating_cb(view_t *view, menu_data_t *m)
{
	(void)menus_goto_file(m, view, m->items[m->pos]+2, 0);
	return 0;
}

/* Menu-specific shortcut handler.  Returns code that specifies both taken
 * actions and what should be done next. */
static KHandlerResponse
rating_khandler(view_t *view, menu_data_t *m, const wchar_t keys[])
{
	if (wcscmp(keys, L"D") == 0 || wcscmp(keys, L"dd") == 0)
	{
		set_rating_star(m->items[m->pos]+2, -1);
		menus_remove_current(m->state);
		return KHR_REFRESH_WINDOW;
	}

	return KHR_UNHANDLED;
}

/* vim: set tabstop=2 softtabstop=2 shiftwidth=2 noexpandtab cinoptions-=(0 : */
/* vim: set cinoptions+=t0 filetype=c : */
