/*
 *  Copyright © 2002 Christophe Fergeau
 *  Copyright © 2003 Marco Pesenti Gritti
 *  Copyright © 2003, 2004 Christian Persch
 *    (ephy-notebook.c)
 *
 *  Copyright © 2008 Free Software Foundation, Inc.
 *    (super-files-notebook.c)
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2, or (at your option)
 *  any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
 *
 *  $Id: super-files-notebook.h 8210 2008-04-11 20:05:25Z chpe $
 */

#ifndef SUPER_FILES_NOTEBOOK_H
#define SUPER_FILES_NOTEBOOK_H

#include <glib.h>
#include <gtk/gtk.h>
#include "super-files-window-slot.h"

G_BEGIN_DECLS

#define SUPER_FILES_TYPE_NOTEBOOK		(super_files_notebook_get_type ())
#define SUPER_FILES_NOTEBOOK(o)		(G_TYPE_CHECK_INSTANCE_CAST ((o), SUPER_FILES_TYPE_NOTEBOOK, SuperFilesNotebook))
#define SUPER_FILES_NOTEBOOK_CLASS(k)		(G_TYPE_CHECK_CLASS_CAST((k), SUPER_FILES_TYPE_NOTEBOOK, SuperFilesNotebookClass))
#define SUPER_FILES_IS_NOTEBOOK(o)		(G_TYPE_CHECK_INSTANCE_TYPE ((o), SUPER_FILES_TYPE_NOTEBOOK))
#define SUPER_FILES_IS_NOTEBOOK_CLASS(k)	(G_TYPE_CHECK_CLASS_TYPE ((k), SUPER_FILES_TYPE_NOTEBOOK))
#define SUPER_FILES_NOTEBOOK_GET_CLASS(o)	(G_TYPE_INSTANCE_GET_CLASS ((o), SUPER_FILES_TYPE_NOTEBOOK, SuperFilesNotebookClass))

typedef struct _SuperFilesNotebookClass	SuperFilesNotebookClass;
typedef struct _SuperFilesNotebook		SuperFilesNotebook;

struct _SuperFilesNotebook
{
	GtkNotebook parent;
};

struct _SuperFilesNotebookClass
{
        GtkNotebookClass parent_class;

	/* Signals */
	void	 (* tab_close_request)  (SuperFilesNotebook *notebook,
					 SuperFilesWindowSlot *slot);
};

GType		super_files_notebook_get_type		(void);

int		super_files_notebook_add_tab	(SuperFilesNotebook *nb,
						 SuperFilesWindowSlot *slot,
						 int position,
						 gboolean jump_to);
gint		super_files_notebook_find_tab_num_at_pos (SuperFilesNotebook *nb,
						   gint 	 abs_x,
						   gint 	 abs_y);
	
void		super_files_notebook_set_show_tabs	(SuperFilesNotebook *nb,
						 gboolean show_tabs);

void		super_files_notebook_set_dnd_enabled (SuperFilesNotebook *nb,
						   gboolean enabled);
void		super_files_notebook_sync_tab_label (SuperFilesNotebook *nb,
						  SuperFilesWindowSlot *slot);
void		super_files_notebook_sync_loading   (SuperFilesNotebook *nb,
						  SuperFilesWindowSlot *slot);

void		super_files_notebook_reorder_child_relative (SuperFilesNotebook *notebook,
						      int	    page_num,
						      int 	    offset);
void		super_files_notebook_set_current_page_relative (SuperFilesNotebook *notebook,
							     int offset);

gboolean        super_files_notebook_can_reorder_child_relative (SuperFilesNotebook *notebook,
							  int	    	page_num,
							  int 	    	offset);
gboolean        super_files_notebook_can_set_current_page_relative (SuperFilesNotebook *notebook,
								 int offset);

G_END_DECLS

#endif /* SUPER_FILES_NOTEBOOK_H */

