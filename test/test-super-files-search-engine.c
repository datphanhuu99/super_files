#include <libsuper-files-private/super-files-search-engine.h>
#include <gtk/gtk.h>

static void
hits_added_cb (SuperFilesSearchEngine *engine, GSList *hits)
{      
	g_print ("hits added\n");
	while (hits) {
		g_print (" - %s\n", (char *)hits->data);
		hits = hits->next;
	}
}

static void
hits_subtracted_cb (SuperFilesSearchEngine *engine, GSList *hits)
{
	g_print ("hits subtracted\n");
	while (hits) {
		g_print (" - %s\n", (char *)hits->data);
		hits = hits->next;
	}
}

static void
finished_cb (SuperFilesSearchEngine *engine)
{
	g_print ("finished!\n");
//	gtk_main_quit ();
}

int 
main (int argc, char* argv[])
{
	SuperFilesSearchEngine *engine;
	SuperFilesQuery *query;
	
	gtk_init (&argc, &argv);

	engine = super_files_search_engine_new ();
	g_signal_connect (engine, "hits-added", 
			  G_CALLBACK (hits_added_cb), NULL);
	g_signal_connect (engine, "hits-subtracted", 
			  G_CALLBACK (hits_subtracted_cb), NULL);
	g_signal_connect (engine, "finished", 
			  G_CALLBACK (finished_cb), NULL);

	query = super_files_query_new ();
	super_files_query_set_file_pattern (query, "richard hult");
	super_files_search_engine_set_query (engine, query);
	g_object_unref (query);

	super_files_search_engine_start (engine);
       
	gtk_main ();
	return 0;
}
