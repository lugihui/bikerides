# include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>
#include <string.h>

/* OVERVIEW
- [X] Datenbank mit Tabelle "rides" initialisieren
- [X] Logiken für:
      - [X] Neuer Eintrag erstellen
      - [X] Eintrag bearbeiten
      - [X] Eintrag löschen
      - [X] Einträge anzeigen
- [X] Menu für die Auswahl dieser Logiken
- [X] Optionen für das Filtern von Einträgen
- [X] Optionen für das Sortieren von Einträgen
- [X] Anzeige einer Statistik (Distanz, Aufstieg, Abfahrt)
- [X] Einträge aus CSV-Datei importieren
- [X] Einträge in CSV-Datei exportieren

TODO
- [ ] Übertragung der Fähigkeiten in eine GUI. Entweder Raylib (scheint
      einfacher, die GuiListView hat aber sehr beschränkte Möglichkeiten)
      oder mit GTK (GtkColumnView bietet sehr viele Möglichkeiten für die
      Sortierung, Auswahl etc., ist aber aufwändiger)
*/

// Struct Ride
struct Ride {
  char date[25];
  char route[250];
  float distance;
  int ascent;
  int descent;
  char time[15];
};

// Function prototypes
int insert_ride(sqlite3 *db);
int update_ride(sqlite3 *db);
int update_date(sqlite3 *db, int id);
int update_route(sqlite3 *db, int id);
int update_distance(sqlite3 *db, int id);
int update_ascent(sqlite3 *db, int id);
int update_descent(sqlite3 *db, int id);
int update_time(sqlite3 *db, int id);
int delete_ride(sqlite3 *db);
int show_rides(sqlite3 *db);
int filter_rides(sqlite3 *db);
int filter_by_date(sqlite3 *db);
int filter_by_route(sqlite3 *db);
int filter_by_distance(sqlite3 *db);
int filter_by_ascent(sqlite3 *db);
int filter_by_descent(sqlite3 *db);
int filter_by_time(sqlite3 *db);
int order_rides(sqlite3 *db);
int order_by_date(sqlite3 *db);
int order_by_route(sqlite3 *db);
int order_by_distance(sqlite3 *db);
int order_by_ascent(sqlite3 *db);
int order_by_descent(sqlite3 *db);
int order_by_time(sqlite3 *db);
int stats(sqlite3 *db);
int import(sqlite3 *db);
int export(sqlite3 *db);
char *next_field(char **str);
void clear_input_buffer(void);


// Main
// ----------------------------------------------------------------------

int main(void)
{
  int rc = 0;                // return code
  sqlite3 *db = NULL;        // Repräsentiert Verbindung Datenbank

  // Open database connection
  const char *db_file_name = "bikerides.db";
  rc = sqlite3_open_v2(db_file_name,
                       &db,
                       SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE,
                       NULL);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "\n-> Can't open database: %s\n", sqlite3_errmsg(db));
    goto cleanup;
  }

  // Create table "rides" if not exists
  const char *sql_create = "CREATE TABLE IF NOT EXISTS rides ("
                           "id INTEGER PRIMARY KEY,"
                           "date TEXT,"
                           "route TEXT NOT NULL,"
                           "distance REAL,"
                           "ascent INTEGER,"
                           "descent INTEGER,"
                           "time TEXT"
                           ");";
  char *create_table_err = NULL;
  rc = sqlite3_exec(db, sql_create, 0, 0, &create_table_err);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "\n-> Can't create table: %s\n", create_table_err);
    sqlite3_free(create_table_err); // Sonst Memory-Leak
    goto cleanup;
  }

  // Menu
  // --------------------------------------------------------------------

  char choice = '\0';

  printf("\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
  printf(  "==============================                 Welcome to Bikerides                  ==============================\n");
  printf(  "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");

  do{
    printf("\n   [N]ew | [U]pdate | [D]elete | [S]how | [F]ilter | [O]rder by | [A]nalytics | [I]mport | [E]xport | [Q]uit\n");
    printf(  "   Enter your choice: ");
    scanf("%c", &choice);
    clear_input_buffer();

    switch (choice) {
      case 'N':
        if (insert_ride(db) != SQLITE_OK) {
          goto cleanup;
        }
        break;
      case 'n':
        if (insert_ride(db) != SQLITE_OK) {
          goto cleanup;
        }
        break;
      case 'U':
        if (update_ride(db) != SQLITE_OK) {
          goto cleanup;
        }
        break;
      case 'u':
        if (update_ride(db) != SQLITE_OK) {
          goto cleanup;
        }
        break;
      case 'D':
        if (delete_ride(db) != SQLITE_OK) {
          goto cleanup;
        }
        break;
      case 'd':
        if (delete_ride(db) != SQLITE_OK) {
          goto cleanup;
        }
        break;
      case 'S':
        if (show_rides(db) != SQLITE_OK) {
          goto cleanup;
        }
        break;
      case 's':
        if (show_rides(db) != SQLITE_OK) {
          goto cleanup;
        }
        break;
      case 'F':
        if (filter_rides(db) != SQLITE_OK) {
          goto cleanup;
        }
        break;
      case 'f':
        if (filter_rides(db) != SQLITE_OK) {
          goto cleanup;
        }
        break;
      case 'O':
        if (order_rides(db) != SQLITE_OK) {
          goto cleanup;
        }
        break;
      case 'o':
        if (order_rides(db) != SQLITE_OK) {
          goto cleanup;
        }
        break;
      case 'A':
        if (stats(db) != SQLITE_OK) {
          goto cleanup;
        }
        break;
      case 'a':
        if (stats(db) != SQLITE_OK) {
          goto cleanup;
        }
        break;
      case 'I':
        if (import(db) != SQLITE_OK) {
          goto cleanup;
        }
        break;
      case 'i':
        if (import(db) != SQLITE_OK) {
          goto cleanup;
        }
        break;
      case 'E':
        if (export(db) != SQLITE_OK) {
          goto cleanup;
        }
        break;
      case 'e':
        if (export(db) != SQLITE_OK) {
          goto cleanup;
        }
        break;
      case 'Q':
        printf("\n   Goodbye!\n\n");
        break;
      case 'q':
        printf("\n   Goodbye!\n\n");
        break;
      default:
        printf("\n-> Not a valid choice.\n");
    }
  }while(choice != 'Q' && choice != 'q');

  // Cleanup
cleanup:
  if (db != NULL) {
    sqlite3_close(db);
  }

  return rc == SQLITE_OK ? 0 : 1;
}


// Insert ride
//-----------------------------------------------------------------------

int insert_ride(sqlite3 *db)
{
  // Get data from user
  struct Ride r;

  printf("\n   Enter ride date (YYYY-MM-DD): ");
  fgets(r.date, sizeof(r.date), stdin);
  r.date[strcspn(r.date, "\n")] = '\0';

  printf("   Enter route: ");
  fgets(r.route, sizeof(r.route), stdin);
  r.route[strcspn(r.route, "\n")] = '\0';

  printf("   Enter distance in kilometers: ");
  scanf("%f", &r.distance);
  clear_input_buffer();

  printf("   Enter ascent in meters: ");
  scanf(" %d", &r.ascent);
  clear_input_buffer();

  printf("   Enter ascent in meters: ");
  scanf(" %d", &r.descent);
  clear_input_buffer();

  printf("   Enter ride time (HH:MM): ");
  fgets(r.time, sizeof(r.time), stdin);
  r.time[strcspn(r.time, "\n")] = '\0';

  // Prepare INSERT statement
  sqlite3_stmt *stmt = NULL;
  const char *sql_insert = "INSERT INTO rides"
                          "(date,route,distance,ascent,descent,time)"
                          "VALUES"
                          "(?, ?, ?, ?, ?, ?);";
  int rc = sqlite3_prepare_v2(db,sql_insert,-1,&stmt,0);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "\n-> Prepare INSERT failed: %s\n", sqlite3_errmsg(db));
    return rc;
  }

  // Bind parameters
  if (sqlite3_bind_text(stmt, 1, r.date, -1, SQLITE_TRANSIENT) != SQLITE_OK ||
      sqlite3_bind_text(stmt, 2, r.route, -1, SQLITE_TRANSIENT) != SQLITE_OK ||
      sqlite3_bind_double(stmt, 3, r.distance) != SQLITE_OK ||
      sqlite3_bind_int(stmt, 4, r.ascent) != SQLITE_OK ||
      sqlite3_bind_int(stmt, 5, r.descent) != SQLITE_OK ||
      sqlite3_bind_text(stmt, 6, r.time, -1, SQLITE_TRANSIENT) != SQLITE_OK) {
    fprintf(stderr, "\n-> Bind INSERT failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return SQLITE_ERROR;
  }

  // Execute insert statement
  rc = sqlite3_step(stmt);
  if (rc != SQLITE_DONE) {
    fprintf(stderr, "\n-> Step INSERT failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return rc;
  }

  sqlite3_finalize(stmt);
  fprintf(stdout, "\n-> New ride inserted successfully\n");
  return SQLITE_OK;
}

// Update ride
//-----------------------------------------------------------------------

int update_ride(sqlite3 *db){

  int id = 0;
  int choice;
  int rc;

  printf("\n   Enter the id of the ride you want to update: ");
  scanf("%d", &id);
  clear_input_buffer();

  printf("\n   What do you want to update:\n   1: date, 2: route, 3: distance, 4:ascent, 5: descent 6: time\n   ");
  scanf("%d", &choice);
  clear_input_buffer();

  switch (choice) {
    case 1:
      if (update_date(db, id) != SQLITE_OK) {
        return SQLITE_ERROR;
      }
      break;
    case 2:
      if (update_route(db, id) != SQLITE_OK) {
        return SQLITE_ERROR;
      }
      break;
    case 3:
      if (update_distance(db, id) != SQLITE_OK) {
        return SQLITE_ERROR;
      }
      break;
    case 4:
      if (update_ascent(db, id) != SQLITE_OK) {
        return SQLITE_ERROR;
      }
      break;
    case 5:
      if (update_descent(db, id) != SQLITE_OK) {
        return SQLITE_ERROR;
      }
      break;
    case 6:
      if (update_time(db, id) != SQLITE_OK) {
        return SQLITE_ERROR;
      }
      break;
    default:
      printf("\n-> Not a valid choice\n");
  }
  return SQLITE_OK;
}

// Update date
//-----------------------------------------------------------------------

int update_date(sqlite3 *db, int id)
{
  // Get new value from user
  char new_value[25];
  printf("\n   Enter new ride date (YYYY-MM-DD): ");
  fgets(new_value, sizeof(new_value), stdin);
  new_value[strcspn(new_value, "\n")] = '\0';

  // Prepare UPDATE date statement
  sqlite3_stmt *stmt = NULL;
  const char *sql_update = "UPDATE rides SET date = ? WHERE id = ?;";
  int rc = sqlite3_prepare_v2(db,sql_update,-1,&stmt,0);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "\n-> Prepare UPDATE date failed: %s\n", sqlite3_errmsg(db));
    return rc;
  }

  // Bind parameters
  if (sqlite3_bind_text(stmt, 1, new_value, -1, SQLITE_TRANSIENT) != SQLITE_OK ||
      sqlite3_bind_int(stmt, 2, id) != SQLITE_OK) {
    fprintf(stderr, "\n-> Bind UPDATE date failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return SQLITE_ERROR;
  }

  // Execute update date statement
  rc = sqlite3_step(stmt);
  if (rc != SQLITE_DONE) {
    fprintf(stderr, "\n-> Step UPDATE date failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return rc;
  }

  sqlite3_finalize(stmt);
  fprintf(stdout, "\n-> Date updated successfully\n");
  return SQLITE_OK;
}

// Update route
//-----------------------------------------------------------------------

int update_route(sqlite3 *db, int id)
{
  // Get new value from user
  char new_value[250];
  printf("\n   Enter new route: ");
  fgets(new_value, sizeof(new_value), stdin);
  new_value[strcspn(new_value, "\n")] = '\0';

  // Prepare UPDATE route statement
  sqlite3_stmt *stmt = NULL;
  const char *sql_update = "UPDATE rides SET route = ? WHERE id = ?;";
  int rc = sqlite3_prepare_v2(db,sql_update,-1,&stmt,0);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "\n-> Prepare UPDATE route failed: %s\n", sqlite3_errmsg(db));
    return rc;
  }

  // Bind parameters
  if (sqlite3_bind_text(stmt, 1, new_value, -1, SQLITE_TRANSIENT) != SQLITE_OK ||
      sqlite3_bind_int(stmt, 2, id) != SQLITE_OK) {
    fprintf(stderr, "\n-> Bind UPDATE route failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return SQLITE_ERROR;
  }

  // Execute update date statement
  rc = sqlite3_step(stmt);
  if (rc != SQLITE_DONE) {
    fprintf(stderr, "\n-> Step UPDATE route failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return rc;
  }

  sqlite3_finalize(stmt);
  fprintf(stdout, "\n-> Route updated successfully\n");
  return SQLITE_OK;
}

// Update distance
//-----------------------------------------------------------------------

int update_distance(sqlite3 *db, int id)
{
  float new_value = 0.0f;
  printf("\n   Enter new distance in kilometers: ");
  scanf("%f", &new_value);
  clear_input_buffer();

  // Prepare UPDATE distance statement
  sqlite3_stmt *stmt = NULL;
  const char *sql_update = "UPDATE rides SET distance = ? WHERE id = ?;";
  int rc = sqlite3_prepare_v2(db,sql_update,-1,&stmt,0);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "\n-> Prepare UPDATE distance failed: %s\n", sqlite3_errmsg(db));
    return rc;
  }

  // Bind parameters
  if (sqlite3_bind_double(stmt, 1, new_value) != SQLITE_OK ||
      sqlite3_bind_int(stmt, 2, id) != SQLITE_OK) {
    fprintf(stderr, "\n-> Bind UPDATE distance failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return SQLITE_ERROR;
  }

  // Execute update distance statement
  rc = sqlite3_step(stmt);
  if (rc != SQLITE_DONE) {
    fprintf(stderr, "\n-> Step UPDATE distance failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return rc;
  }

  sqlite3_finalize(stmt);
  fprintf(stdout, "\n-> Distance updated successfully\n");
  return SQLITE_OK;
}

// Update ascent
//-----------------------------------------------------------------------

int update_ascent(sqlite3 *db, int id)
{
  // Get data from user
  int new_value = 0;
  printf("\n   Enter new ascent in meters: ");
  scanf("%d", &new_value);
  clear_input_buffer();

  // Prepare UPDATE ascent statement
  sqlite3_stmt *stmt = NULL;
  const char *sql_update = "UPDATE rides SET ascent = ? WHERE id = ?;";
  int rc = sqlite3_prepare_v2(db,sql_update,-1,&stmt,0);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "\n-> Prepare UPDATE ascent failed: %s\n", sqlite3_errmsg(db));
    return rc;
  }

  // Bind parameters
  if (sqlite3_bind_int(stmt, 1, new_value) != SQLITE_OK ||
      sqlite3_bind_int(stmt, 2, id) != SQLITE_OK) {
    fprintf(stderr, "\n-> Bind UPDATE ascent failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return SQLITE_ERROR;
  }

  // Execute update ascent statement
  rc = sqlite3_step(stmt);
  if (rc != SQLITE_DONE) {
    fprintf(stderr, "\n-> Step UPDATE ascent failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return rc;
  }

  sqlite3_finalize(stmt);
  fprintf(stdout, "\n-> Ascent updated successfully\n");
  return SQLITE_OK;
}

// Update descent
//-----------------------------------------------------------------------

int update_descent(sqlite3 *db, int id)
{
  // Get data from user
  int new_value = 0;
  printf("\n   Enter new descent in meters: ");
  scanf("%d", &new_value);
  clear_input_buffer();

  // Prepare UPDATE ascent statement
  sqlite3_stmt *stmt = NULL;
  const char *sql_update = "UPDATE rides SET descent = ? WHERE id = ?;";
  int rc = sqlite3_prepare_v2(db,sql_update,-1,&stmt,0);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "\n-> Prepare UPDATE descent failed: %s\n", sqlite3_errmsg(db));
    return rc;
  }

  // Bind parameters
  if (sqlite3_bind_int(stmt, 1, new_value) != SQLITE_OK ||
      sqlite3_bind_int(stmt, 2, id) != SQLITE_OK) {
    fprintf(stderr, "\n-> Bind UPDATE descent failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return SQLITE_ERROR;
  }

  // Execute update descent statement
  rc = sqlite3_step(stmt);
  if (rc != SQLITE_DONE) {
    fprintf(stderr, "\n-> Step UPDATE descent failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return rc;
  }

  sqlite3_finalize(stmt);
  fprintf(stdout, "\n-> Descent updated successfully\n");
  return SQLITE_OK;
}

// Update ride time
//-----------------------------------------------------------------------

int update_time(sqlite3 *db, int id)
{
  // Get new value from user
  char new_value[15];
  printf("\n   Enter new time (HH:MM): ");
  fgets(new_value, sizeof(new_value), stdin);
  new_value[strcspn(new_value, "\n")] = '\0';

  // Prepare UPDATE route statement
  sqlite3_stmt *stmt = NULL;
  const char *sql_update = "UPDATE rides SET time = ? WHERE id = ?;";
  int rc = sqlite3_prepare_v2(db,sql_update,-1,&stmt,0);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "\n-> Prepare UPDATE time failed: %s\n", sqlite3_errmsg(db));
    return rc;
  }

  // Bind parameters
  if (sqlite3_bind_text(stmt, 1, new_value, -1, SQLITE_TRANSIENT) != SQLITE_OK ||
      sqlite3_bind_int(stmt, 2, id) != SQLITE_OK) {
    fprintf(stderr, "\n-> Bind UPDATE time failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return SQLITE_ERROR;
  }

  // Execute update time statement
  rc = sqlite3_step(stmt);
  if (rc != SQLITE_DONE) {
    fprintf(stderr, "\n-> Step UPDATE time failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return rc;
  }

  sqlite3_finalize(stmt);
  fprintf(stdout, "\n-> Time updated successfully");
  return SQLITE_OK;
}

// Delete ride
//-----------------------------------------------------------------------

int delete_ride(sqlite3 *db)
{
  // Get Data from User
  int id = 0;
  char choice;
  printf("\n   Enter the id of the ride to be deleted: ");
  scanf("%d", &id);
  clear_input_buffer();
  printf("\n   Do you really want to delete ride number %d?\n   Enter [y]es or [n]o: ", id);
  scanf("%c", &choice);
  clear_input_buffer();
  if (choice == 'n' || choice == 'N') {
    printf("\n-> Deletion cancelled\n");
    return SQLITE_OK;
  }
  if (choice != 'Y' && choice != 'y' && choice != 'n' && choice != 'N') {
    printf("-> Not a valid option\n");
    return SQLITE_OK;
  }

  // Prepare DELETE statement
  sqlite3_stmt *stmt = NULL;
  const char *sql_delete = "DELETE FROM rides WHERE id = ?;";
  int rc = sqlite3_prepare_v2(db,sql_delete,-1,&stmt,0);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Prepare DELETE failed: %s\n", sqlite3_errmsg(db));
    return rc;
  }

  // bind DELETE parameter
  rc = sqlite3_bind_int(stmt, 1, id);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "\n-> Bind DELETE failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return SQLITE_ERROR;
  }

  // Execute DELETE statement
  rc = sqlite3_step(stmt);
  if (rc != SQLITE_DONE) {
    fprintf(stderr, "\n-> Step DELETE failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return rc;
  }

  sqlite3_finalize(stmt);
  fprintf(stdout, "\n-> Ride deleted successfully\n");
  return SQLITE_OK;
}

// Show ride
//-----------------------------------------------------------------------

int show_rides(sqlite3 *db)
{
  sqlite3_stmt *stmt = NULL;
  const char *sql_select_all = "SELECT * FROM rides;";
  int rc = sqlite3_prepare_v2(db,sql_select_all,-1,&stmt,0);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Prepare SELECT all rides failed: %s\n", sqlite3_errmsg(db));
    return rc;
  }

  printf("\n");
  printf("%6s | %-10s | %-65s | %-6s | %-4s | %-4s | %-5s\n", "ID", "Date", "Route", "Dist", "Asc", "Desc", "Time");
  printf(" ----- | ---------- | ----------------------------------------------------------------- | ------ | ---- | ---- | ----- \n");
  while (sqlite3_step(stmt) == SQLITE_ROW) {
    printf("%6d | %10s | %-65s | %6.1f | %4d | %4d | %5s\n",
           sqlite3_column_int(stmt, 0),
           sqlite3_column_text(stmt, 1),
           sqlite3_column_text(stmt, 2),
           sqlite3_column_double(stmt, 3),
           sqlite3_column_int(stmt, 4),
           sqlite3_column_int(stmt, 5),
           sqlite3_column_text(stmt, 6)
           );
  }
  printf("\n");
  sqlite3_finalize(stmt);
  return SQLITE_OK;
}

// Filter rides
//-----------------------------------------------------------------------

int filter_rides(sqlite3 *db)
{
  // Get data from user
  int choice;

  printf("\n   Which filter would you like to use:\n   1: date, 2: route, 3: distance, 4:ascent, 5: descent 6: time\n   ");
  scanf("%d", &choice);
  clear_input_buffer();

  switch (choice) {
    case 1:
      if (filter_by_date(db) != SQLITE_OK) {
        return SQLITE_ERROR;
      }
      break;
    case 2:
      if (filter_by_route(db) != SQLITE_OK) {
        return SQLITE_ERROR;
      }
      break;
    case 3:
      if (filter_by_distance(db) != SQLITE_OK) {
        return SQLITE_ERROR;
      }
      break;
    case 4:
      if (filter_by_ascent(db) != SQLITE_OK) {
        return SQLITE_ERROR;
      }
      break;
    case 5:
      if (filter_by_descent(db) != SQLITE_OK) {
        return SQLITE_ERROR;
      }
      break;
    case 6:
      if (filter_by_time(db) != SQLITE_OK) {
        return SQLITE_ERROR;
      }
      break;
    default:
      printf("\n-> Not a valid choice\n");
  }
  return SQLITE_OK;
}

// Filter by date
//-----------------------------------------------------------------------

int filter_by_date(sqlite3 *db)
{
  // Get data from user
  char date_min[15];
  char date_max[15];
  printf("\n   Enter the date minimum (YYYY:HH:MM): ");
  fgets(date_min, sizeof(date_min), stdin);
  date_min[strcspn(date_min, "\n")] = '\0';
  printf("   Enter the date maximum (YYYY:HH:MM): ");
  fgets(date_max, sizeof(date_max), stdin);
  date_max[strcspn(date_max, "\n")] = '\0';

  // Prepare SELECT with filter date statement
  sqlite3_stmt *stmt = NULL;
  const char *sql_select_filter_date = "SELECT * FROM rides WHERE date > ? AND date < ?;";
  int rc = sqlite3_prepare_v2(db,sql_select_filter_date,-1,&stmt,0);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "\n-> Prepare SELECT with filter date failed: %s\n", sqlite3_errmsg(db));
    return rc;
  }

  // Bind parameters
  if (sqlite3_bind_text(stmt, 1, date_min, -1, SQLITE_TRANSIENT) != SQLITE_OK ||
      sqlite3_bind_text(stmt, 2, date_max, -1, SQLITE_TRANSIENT) != SQLITE_OK) {
    fprintf(stderr, "\n-> Bind SELECT with filter date failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return SQLITE_ERROR;
  }

  // Execute SELECT with filter time statement
  printf("\n");
  printf("%3s | %-10s | %-65s | %-6s | %-4s | %-4s | %-5s\n", "ID", "Date", "Route", "Dist", "Asc", "Desc", "Time");
  printf(" -- | ---------- | ----------------------------------------------------------------- | ------ | ---- | ---- | ----- \n");
  while (sqlite3_step(stmt) == SQLITE_ROW) {
    printf("%3d | %10s | %-65s | %6.1f | %4d | %4d | %5s\n",
           sqlite3_column_int(stmt, 0),
           sqlite3_column_text(stmt, 1),
           sqlite3_column_text(stmt, 2),
           sqlite3_column_double(stmt, 3),
           sqlite3_column_int(stmt, 4),
           sqlite3_column_int(stmt, 5),
           sqlite3_column_text(stmt, 6)
           );
  }
  printf("\n");
  sqlite3_finalize(stmt);
  return SQLITE_OK;
}


// Filter by route
//-----------------------------------------------------------------------

int filter_by_route(sqlite3 *db)
{
  // Get data from user
  char route_contains[240];
  printf("\n   Enter part of the route (with %% as placeholder): ");
  fgets(route_contains, sizeof(route_contains), stdin);
  route_contains[strcspn(route_contains, "\n")] = '\0';

  // Prepare SELECT with filter route statement
  sqlite3_stmt *stmt = NULL;
  const char *sql_select_filter_route = "SELECT * FROM rides WHERE route LIKE ?;";
  int rc = sqlite3_prepare_v2(db,sql_select_filter_route,-1,&stmt,0);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "\n-> Prepare SELECT with filter route failed: %s\n", sqlite3_errmsg(db));
    return rc;
  }

  // Bind parameters
  if (sqlite3_bind_text(stmt, 1, route_contains, -1, SQLITE_TRANSIENT) != SQLITE_OK) {
    fprintf(stderr, "\n-> Bind SELECT with filter route failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return SQLITE_ERROR;
  }

  // Execute SELECT with filter route statement
  printf("\n");
  printf("%3s | %-10s | %-65s | %-6s | %-4s | %-4s | %-5s\n", "ID", "Date", "Route", "Dist", "Asc", "Desc", "Time");
  printf(" -- | ---------- | ----------------------------------------------------------------- | ------ | ---- | ---- | ----- \n");
  while (sqlite3_step(stmt) == SQLITE_ROW) {
    printf("%3d | %10s | %-65s | %6.1f | %4d | %4d | %5s\n",
           sqlite3_column_int(stmt, 0),
           sqlite3_column_text(stmt, 1),
           sqlite3_column_text(stmt, 2),
           sqlite3_column_double(stmt, 3),
           sqlite3_column_int(stmt, 4),
           sqlite3_column_int(stmt, 5),
           sqlite3_column_text(stmt, 6)
           );
  }
  printf("\n");
  sqlite3_finalize(stmt);
  return SQLITE_OK;
}

// Filter by distance
//-----------------------------------------------------------------------

int filter_by_distance(sqlite3 *db)
{
  // Get data from user
  float distance_min = 0.0f;
  float distance_max = 0.0f;
  printf("\n   Enter the distance minimum in km: ");
  scanf(" %f", &distance_min);
  clear_input_buffer();
  printf("   Enter the distance maximum in km: ");
  scanf(" %f", &distance_max);
  clear_input_buffer();

  // Prepare SELECT with filter distance statement
  sqlite3_stmt *stmt = NULL;
  const char *sql_select_filter_distance = "SELECT * FROM rides WHERE distance > ? AND distance < ?;";
  int rc = sqlite3_prepare_v2(db,sql_select_filter_distance,-1,&stmt,0);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "\n-> Prepare SELECT with filter distance failed: %s\n", sqlite3_errmsg(db));
    return rc;
  }

  // Bind parameters
  if (sqlite3_bind_double(stmt, 1, distance_min) != SQLITE_OK ||
      sqlite3_bind_double(stmt, 2, distance_max) != SQLITE_OK) {
    fprintf(stderr, "\n-> Bind SELECT with filter distance failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return SQLITE_ERROR;
  }

  // Execute SELECT with filter distance statement
  printf("\n");
  printf("%3s | %-10s | %-65s | %-6s | %-4s | %-4s | %-5s\n", "ID", "Date", "Route", "Dist", "Asc", "Desc", "Time");
  printf(" -- | ---------- | ----------------------------------------------------------------- | ------ | ---- | ---- | ----- \n");
  while (sqlite3_step(stmt) == SQLITE_ROW) {
    printf("%3d | %10s | %-65s | %6.1f | %4d | %4d | %5s\n",
           sqlite3_column_int(stmt, 0),
           sqlite3_column_text(stmt, 1),
           sqlite3_column_text(stmt, 2),
           sqlite3_column_double(stmt, 3),
           sqlite3_column_int(stmt, 4),
           sqlite3_column_int(stmt, 5),
           sqlite3_column_text(stmt, 6)
           );
  }
  printf("\n");
  sqlite3_finalize(stmt);
  return SQLITE_OK;
}

// Filter by ascent
//-----------------------------------------------------------------------

int filter_by_ascent(sqlite3 *db)
{
  // Get data from user
  int ascent_min = 0;
  int ascent_max = 0;
  printf("\n   Enter the ascent minimum in km: ");
  scanf(" %d", &ascent_min);
  clear_input_buffer();
  printf("   Enter the ascent maximum in km: ");
  scanf(" %d", &ascent_max);
  clear_input_buffer();

  // Prepare SELECT with filter ascent statement
  sqlite3_stmt *stmt = NULL;
  const char *sql_select_filter_ascent = "SELECT * FROM rides WHERE ascent > ? AND ascent < ?;";
  int rc = sqlite3_prepare_v2(db,sql_select_filter_ascent,-1,&stmt,0);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "\n-> Prepare SELECT with filter ascent failed: %s\n", sqlite3_errmsg(db));
    return rc;
  }

  // Bind parameters
  if (sqlite3_bind_int(stmt, 1, ascent_min) != SQLITE_OK ||
      sqlite3_bind_int(stmt, 2, ascent_max) != SQLITE_OK) {
    fprintf(stderr, "\n-> Bind SELECT with filter ascent failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return SQLITE_ERROR;
  }

  // Execute SELECT with filter ascent statement
  printf("\n");
  printf("%3s | %-10s | %-65s | %-6s | %-4s | %-4s | %-5s\n", "ID", "Date", "Route", "Dist", "Asc", "Desc", "Time");
  printf(" -- | ---------- | ----------------------------------------------------------------- | ------ | ---- | ---- | ----- \n");
  while (sqlite3_step(stmt) == SQLITE_ROW) {
    printf("%3d | %10s | %-65s | %6.1f | %4d | %4d | %5s\n",
           sqlite3_column_int(stmt, 0),
           sqlite3_column_text(stmt, 1),
           sqlite3_column_text(stmt, 2),
           sqlite3_column_double(stmt, 3),
           sqlite3_column_int(stmt, 4),
           sqlite3_column_int(stmt, 5),
           sqlite3_column_text(stmt, 6)
           );
  }
  printf("\n");
  sqlite3_finalize(stmt);
  return SQLITE_OK;
}

// Filter by descent
//-----------------------------------------------------------------------

int filter_by_descent(sqlite3 *db)
{
  // Get data from user
  int descent_min = 0;
  int descent_max = 0;
  printf("\n   Enter the ascent minimum in km: ");
  scanf(" %d", &descent_min);
  clear_input_buffer();
  printf("   Enter the ascent maximum in km: ");
  scanf(" %d", &descent_max);
  clear_input_buffer();

  // Prepare SELECT with filter descent statement
  sqlite3_stmt *stmt = NULL;
  const char *sql_select_filter_descent = "SELECT * FROM rides WHERE descent > ? AND descent < ?;";
  int rc = sqlite3_prepare_v2(db,sql_select_filter_descent,-1,&stmt,0);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "\n-> Prepare SELECT with filter descent failed: %s\n", sqlite3_errmsg(db));
    return rc;
  }

  // Bind parameters
  if (sqlite3_bind_int(stmt, 1, descent_min) != SQLITE_OK ||
      sqlite3_bind_int(stmt, 2, descent_max) != SQLITE_OK) {
    fprintf(stderr, "\n-> Bind SELECT with filter descent failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return SQLITE_ERROR;
  }

  // Execute SELECT with filter ascent statement
  printf("\n");
  printf("%3s | %-10s | %-65s | %-6s | %-4s | %-4s | %-5s\n", "ID", "Date", "Route", "Dist", "Asc", "Desc", "Time");
  printf(" -- | ---------- | ----------------------------------------------------------------- | ------ | ---- | ---- | ----- \n");
  while (sqlite3_step(stmt) == SQLITE_ROW) {
    printf("%3d | %10s | %-65s | %6.1f | %4d | %4d | %5s\n",
           sqlite3_column_int(stmt, 0),
           sqlite3_column_text(stmt, 1),
           sqlite3_column_text(stmt, 2),
           sqlite3_column_double(stmt, 3),
           sqlite3_column_int(stmt, 4),
           sqlite3_column_int(stmt, 5),
           sqlite3_column_text(stmt, 6)
           );
  }
  printf("\n");
  sqlite3_finalize(stmt);
  return SQLITE_OK;
}

// Filter by time
//-----------------------------------------------------------------------

int filter_by_time(sqlite3 *db)
{
  // Get data from user
  char time_min[15];
  char time_max[15];
  printf("\n   Enter the time minimum (HH:MM): ");
  fgets(time_min, sizeof(time_min), stdin);
  time_min[strcspn(time_min, "\n")] = '\0';
  printf("   Enter the time maximum (HH:MM): ");
  fgets(time_max, sizeof(time_max), stdin);
  time_max[strcspn(time_max, "\n")] = '\0';

  // Prepare SELECT with filter time statement
  sqlite3_stmt *stmt = NULL;
  const char *sql_select_filter_time = "SELECT * FROM rides WHERE time > ? AND time < ?;";
  int rc = sqlite3_prepare_v2(db,sql_select_filter_time,-1,&stmt,0);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "\n-> Prepare SELECT with filter time failed: %s\n", sqlite3_errmsg(db));
    return rc;
  }

  // Bind parameters
  if (sqlite3_bind_text(stmt, 1, time_min, -1, SQLITE_TRANSIENT) != SQLITE_OK ||
      sqlite3_bind_text(stmt, 2, time_max, -1, SQLITE_TRANSIENT) != SQLITE_OK) {
    fprintf(stderr, "\n-> Bind SELECT with filter time failed: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return SQLITE_ERROR;
  }

  // Execute SELECT with filter time statement
  printf("\n");
  printf("%3s | %-10s | %-65s | %-6s | %-4s | %-4s | %-5s\n", "ID", "Date", "Route", "Dist", "Asc", "Desc", "Time");
  printf(" -- | ---------- | ----------------------------------------------------------------- | ------ | ---- | ---- | ----- \n");
  while (sqlite3_step(stmt) == SQLITE_ROW) {
    printf("%3d | %10s | %-65s | %6.1f | %4d | %4d | %5s\n",
           sqlite3_column_int(stmt, 0),
           sqlite3_column_text(stmt, 1),
           sqlite3_column_text(stmt, 2),
           sqlite3_column_double(stmt, 3),
           sqlite3_column_int(stmt, 4),
           sqlite3_column_int(stmt, 5),
           sqlite3_column_text(stmt, 6)
           );
  }
  printf("\n");
  sqlite3_finalize(stmt);
  return SQLITE_OK;
}

// Order rides
//-----------------------------------------------------------------------

int order_rides(sqlite3 *db)
{
  // Get data from user
  int choice;
  printf("   Would you like to order the rides by:\n   1: date, 2: route, 3: distance, 4:ascent, 5: descent 6: time?\n   ");
  scanf("%d", &choice);
  clear_input_buffer();

  switch (choice) {
    case 1:
      if (order_by_date(db) != SQLITE_OK) {
        return SQLITE_ERROR;
      }
      break;
    case 2:
      if (order_by_route(db) != SQLITE_OK) {
        return SQLITE_ERROR;
      }
      break;
    case 3:
      if (order_by_distance(db) != SQLITE_OK) {
        return SQLITE_ERROR;
      }
      break;
    case 4:
      if (order_by_ascent(db) != SQLITE_OK) {
        return SQLITE_ERROR;
      }
      break;
    case 5:
      if (order_by_descent(db) != SQLITE_OK) {
        return SQLITE_ERROR;
      }
      break;
    case 6:
      if (order_by_time(db) != SQLITE_OK) {
        return SQLITE_ERROR;
      }
      break;
    default:
      printf("\n-> Not a valid choice\n");
  }
  return SQLITE_OK;
}


// Order by date
//-----------------------------------------------------------------------

int order_by_date(sqlite3 *db)
{
  int choice;
  printf("   1: oldest first, 2: newest first?\n   ");
  scanf("%d", &choice);
  clear_input_buffer();

  sqlite3_stmt *stmt = NULL;
  if (choice == 1) {
    const char *sql_select_order_by_date = "SELECT * FROM rides ORDER BY date ASC;";
    int rc = sqlite3_prepare_v2(db,sql_select_order_by_date,-1,&stmt,0);
    if (rc != SQLITE_OK) {
      fprintf(stderr, "\n-> Prepare SELECT with ORDER BY date ASC failed: %s\n", sqlite3_errmsg(db));
      return rc;
    }
  }
  else if (choice == 2) {
    const char *sql_select_order_by_date = "SELECT * FROM rides ORDER BY date DESC;";
    int rc = sqlite3_prepare_v2(db,sql_select_order_by_date,-1,&stmt,0);
    if (rc != SQLITE_OK) {
      fprintf(stderr, "\n-> Prepare SELECT with ORDER BY date DESC failed: %s\n", sqlite3_errmsg(db));
      return rc;
    }
  }
  else {
    printf("\n-> Not a valid choice\n");
  }

  // Execute SELECT with order by date statement
  printf("\n");
  printf("%3s | %-10s | %-65s | %-6s | %-4s | %-4s | %-5s\n", "ID", "Date", "Route", "Dist", "Asc", "Desc", "Time");
  printf(" -- | ---------- | ----------------------------------------------------------------- | ------ | ---- | ---- | ----- \n");
  while (sqlite3_step(stmt) == SQLITE_ROW) {
    printf("%3d | %10s | %-65s | %6.1f | %4d | %4d | %5s\n",
           sqlite3_column_int(stmt, 0),
           sqlite3_column_text(stmt, 1),
           sqlite3_column_text(stmt, 2),
           sqlite3_column_double(stmt, 3),
           sqlite3_column_int(stmt, 4),
           sqlite3_column_int(stmt, 5),
           sqlite3_column_text(stmt, 6)
           );
  }
  printf("\n");
  sqlite3_finalize(stmt);
  return SQLITE_OK;
}

// Order by route
//-----------------------------------------------------------------------

int order_by_route(sqlite3 *db)
{
  int choice;
  printf("   a: A-Z, z: Z-A\n   ");
  scanf("%c", &choice);
  clear_input_buffer();

  sqlite3_stmt *stmt = NULL;
  if (choice == 'a' || choice == 'A') {
    const char *sql_select_order_by_route = "SELECT * FROM rides ORDER BY route ASC;";
    int rc = sqlite3_prepare_v2(db,sql_select_order_by_route,-1,&stmt,0);
    if (rc != SQLITE_OK) {
      fprintf(stderr, "\n-> Prepare SELECT with ORDER BY route ASC failed: %s\n", sqlite3_errmsg(db));
      return rc;
    }
  }
  else if (choice == 'z' || choice == 'Z') {
    const char *sql_select_order_by_route = "SELECT * FROM rides ORDER BY route DESC;";
    int rc = sqlite3_prepare_v2(db,sql_select_order_by_route,-1,&stmt,0);
    if (rc != SQLITE_OK) {
      fprintf(stderr, "\n-> Prepare SELECT with ORDER BY route DESC failed: %s\n", sqlite3_errmsg(db));
      return rc;
    }
  }
  else {
    printf("\n-> Not a valid choice\n");
  }

  // Execute SELECT with order by route statement
  printf("\n");
  printf("%3s | %-10s | %-65s | %-6s | %-4s | %-4s | %-5s\n", "ID", "Date", "Route", "Dist", "Asc", "Desc", "Time");
  printf(" -- | ---------- | ----------------------------------------------------------------- | ------ | ---- | ---- | ----- \n");
  while (sqlite3_step(stmt) == SQLITE_ROW) {
    printf("%3d | %10s | %-65s | %6.1f | %4d | %4d | %5s\n",
           sqlite3_column_int(stmt, 0),
           sqlite3_column_text(stmt, 1),
           sqlite3_column_text(stmt, 2),
           sqlite3_column_double(stmt, 3),
           sqlite3_column_int(stmt, 4),
           sqlite3_column_int(stmt, 5),
           sqlite3_column_text(stmt, 6)
           );
  }
  printf("\n");
  sqlite3_finalize(stmt);
  return SQLITE_OK;
}

// Order by distance
//-----------------------------------------------------------------------

int order_by_distance(sqlite3 *db)
{
  int choice;
  printf("   1: shortest first, 2: longest first\n   ");
  scanf("%d", &choice);
  clear_input_buffer();

  sqlite3_stmt *stmt = NULL;
  if (choice == 1) {
    const char *sql_select_order_by_distance = "SELECT * FROM rides ORDER BY distance ASC;";
    int rc = sqlite3_prepare_v2(db,sql_select_order_by_distance,-1,&stmt,0);
    if (rc != SQLITE_OK) {
      fprintf(stderr, "\n-> Prepare SELECT with ORDER BY distance ASC failed: %s\n", sqlite3_errmsg(db));
      return rc;
    }
  }
  else if (choice == 2) {
    const char *sql_select_order_by_distance = "SELECT * FROM rides ORDER BY distance DESC;";
    int rc = sqlite3_prepare_v2(db,sql_select_order_by_distance,-1,&stmt,0);
    if (rc != SQLITE_OK) {
      fprintf(stderr, "\n-> Prepare SELECT with ORDER BY distance DESC failed: %s\n", sqlite3_errmsg(db));
      return rc;
    }
  }
  else {
    printf("\n-> Not a valid choice\n");
  }

  // Execute SELECT with order by distance statement
  printf("\n");
  printf("%3s | %-10s | %-65s | %-6s | %-4s | %-4s | %-5s\n", "ID", "Date", "Route", "Dist", "Asc", "Desc", "Time");
  printf(" -- | ---------- | ----------------------------------------------------------------- | ------ | ---- | ---- | ----- \n");
  while (sqlite3_step(stmt) == SQLITE_ROW) {
    printf("%3d | %10s | %-65s | %6.1f | %4d | %4d | %5s\n",
           sqlite3_column_int(stmt, 0),
           sqlite3_column_text(stmt, 1),
           sqlite3_column_text(stmt, 2),
           sqlite3_column_double(stmt, 3),
           sqlite3_column_int(stmt, 4),
           sqlite3_column_int(stmt, 5),
           sqlite3_column_text(stmt, 6)
           );
  }
  printf("\n");
  sqlite3_finalize(stmt);
  return SQLITE_OK;
}

// Order by ascent
//-----------------------------------------------------------------------

int order_by_ascent(sqlite3 *db)
{
  int choice;
  printf("   1: shortest first, 2: longest first\n   ");
  scanf("%d", &choice);
  clear_input_buffer();

  sqlite3_stmt *stmt = NULL;
  if (choice == 1) {
    const char *sql_select_order_by_ascent = "SELECT * FROM rides ORDER BY ascent ASC;";
    int rc = sqlite3_prepare_v2(db,sql_select_order_by_ascent,-1,&stmt,0);
    if (rc != SQLITE_OK) {
      fprintf(stderr, "\n-> Prepare SELECT with ORDER BY ascent ASC failed: %s\n", sqlite3_errmsg(db));
      return rc;
    }
  }
  else if (choice == 2) {
    const char *sql_select_order_by_ascent = "SELECT * FROM rides ORDER BY ascent DESC;";
    int rc = sqlite3_prepare_v2(db,sql_select_order_by_ascent,-1,&stmt,0);
    if (rc != SQLITE_OK) {
      fprintf(stderr, "\n-> Prepare SELECT with ORDER BY ascent DESC failed: %s\n", sqlite3_errmsg(db));
      return rc;
    }
  }
  else {
    printf("\n-> Not a valid choice\n");
  }

  // Execute SELECT with order by ascent statement
  printf("\n");
  printf("%3s | %-10s | %-65s | %-6s | %-4s | %-4s | %-5s\n", "ID", "Date", "Route", "Dist", "Asc", "Desc", "Time");
  printf(" -- | ---------- | ----------------------------------------------------------------- | ------ | ---- | ---- | ----- \n");
  while (sqlite3_step(stmt) == SQLITE_ROW) {
    printf("%3d | %10s | %-65s | %6.1f | %4d | %4d | %5s\n",
           sqlite3_column_int(stmt, 0),
           sqlite3_column_text(stmt, 1),
           sqlite3_column_text(stmt, 2),
           sqlite3_column_double(stmt, 3),
           sqlite3_column_int(stmt, 4),
           sqlite3_column_int(stmt, 5),
           sqlite3_column_text(stmt, 6)
           );
  }
  printf("\n");
  sqlite3_finalize(stmt);
  return SQLITE_OK;
}


// Order by descent
//-----------------------------------------------------------------------

int order_by_descent(sqlite3 *db)
{
  int choice;
  printf("   1: shortest first, 2: longest first\n   ");
  scanf("%d", &choice);
  clear_input_buffer();

  sqlite3_stmt *stmt = NULL;
  if (choice == 1) {
    const char *sql_select_order_by_descent = "SELECT * FROM rides ORDER BY descent ASC;";
    int rc = sqlite3_prepare_v2(db,sql_select_order_by_descent,-1,&stmt,0);
    if (rc != SQLITE_OK) {
      fprintf(stderr, "\n-> Prepare SELECT with ORDER BY descent ASC failed: %s\n", sqlite3_errmsg(db));
      return rc;
    }
  }
  else if (choice == 2) {
    const char *sql_select_order_by_descent = "SELECT * FROM rides ORDER BY descent DESC;";
    int rc = sqlite3_prepare_v2(db,sql_select_order_by_descent,-1,&stmt,0);
    if (rc != SQLITE_OK) {
      fprintf(stderr, "\n-> Prepare SELECT with ORDER BY descent DESC failed: %s\n", sqlite3_errmsg(db));
      return rc;
    }
  }
  else {
    printf("\n-> Not a valid choice\n");
  }

  // Execute SELECT with order by descent statement
  printf("\n");
  printf("%3s | %-10s | %-65s | %-6s | %-4s | %-4s | %-5s\n", "ID", "Date", "Route", "Dist", "Asc", "Desc", "Time");
  printf(" -- | ---------- | ----------------------------------------------------------------- | ------ | ---- | ---- | ----- \n");
  while (sqlite3_step(stmt) == SQLITE_ROW) {
    printf("%3d | %10s | %-65s | %6.1f | %4d | %4d | %5s\n",
           sqlite3_column_int(stmt, 0),
           sqlite3_column_text(stmt, 1),
           sqlite3_column_text(stmt, 2),
           sqlite3_column_double(stmt, 3),
           sqlite3_column_int(stmt, 4),
           sqlite3_column_int(stmt, 5),
           sqlite3_column_text(stmt, 6)
           );
  }
  printf("\n");
  sqlite3_finalize(stmt);
  return SQLITE_OK;
}


// Order by time
//-----------------------------------------------------------------------

int order_by_time(sqlite3 *db)
{
  int choice;
  printf("   1: shortest first, 2: longest first\n   ");
  scanf("%d", &choice);
  clear_input_buffer();

  sqlite3_stmt *stmt = NULL;
  if (choice == 1) {
    const char *sql_select_order_by_time = "SELECT * FROM rides ORDER BY time ASC;";
    int rc = sqlite3_prepare_v2(db,sql_select_order_by_time,-1,&stmt,0);
    if (rc != SQLITE_OK) {
      fprintf(stderr, "\n-> Prepare SELECT with ORDER BY time ASC failed: %s\n", sqlite3_errmsg(db));
      return rc;
    }
  }
  else if (choice == 2) {
    const char *sql_select_order_by_time = "SELECT * FROM rides ORDER BY time DESC;";
    int rc = sqlite3_prepare_v2(db,sql_select_order_by_time,-1,&stmt,0);
    if (rc != SQLITE_OK) {
      fprintf(stderr, "\n-> Prepare SELECT with ORDER BY time DESC failed: %s\n", sqlite3_errmsg(db));
      return rc;
    }
  }
  else {
    printf("\n-> Not a valid choice\n");
  }

  // Execute SELECT with order by time statement
  printf("\n");
  printf("%3s | %-10s | %-65s | %-6s | %-4s | %-4s | %-5s\n", "ID", "Date", "Route", "Dist", "Asc", "Desc", "Time");
  printf(" -- | ---------- | ----------------------------------------------------------------- | ------ | ---- | ---- | ----- \n");
  while (sqlite3_step(stmt) == SQLITE_ROW) {
    printf("%3d | %10s | %-65s | %6.1f | %4d | %4d | %5s\n",
           sqlite3_column_int(stmt, 0),
           sqlite3_column_text(stmt, 1),
           sqlite3_column_text(stmt, 2),
           sqlite3_column_double(stmt, 3),
           sqlite3_column_int(stmt, 4),
           sqlite3_column_int(stmt, 5),
           sqlite3_column_text(stmt, 6)
           );
  }
  printf("\n");
  sqlite3_finalize(stmt);
  return SQLITE_OK;

}


// Analytics -> Stats
//-----------------------------------------------------------------------
int stats(sqlite3 *db)
{
  float total_distance = 0.0f;
  int total_ascent = 0;
  int total_descent = 0;

  sqlite3_stmt *stmt = NULL;
  const char *sql_stats = "SELECT "
                          "COALESCE(SUM(distance), 0), "
                          "COALESCE(SUM(ascent), 0), "
                          "COALESCE(SUM(descent), 0) "
                          "FROM rides;";
  int rc = sqlite3_prepare_v2(db,sql_stats,-1,&stmt,0);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "\n-> Prepare SELECT SUM failed: %s\n", sqlite3_errmsg(db));
    return rc;
  }

  while (sqlite3_step(stmt) == SQLITE_ROW) {
    total_distance = sqlite3_column_double(stmt, 0);
    total_ascent = sqlite3_column_int(stmt, 1);
    total_descent = sqlite3_column_int(stmt, 2);
  }
  printf("\n");
  printf("   Total distance: \t%.1f kilometers\n", total_distance);
  printf("   Total ascent: \t%d meters\n", total_ascent);
  printf("   Total descent: \t%d meters\n", total_descent);
  sqlite3_finalize(stmt);
  return SQLITE_OK;
}

// Import Data from CSV
//----------------------------------------------------------------------
int import(sqlite3 *db)
{
  // Get filename
  char filename[256];
  printf("\n   Enter filename: " );
  fgets(filename, sizeof(filename), stdin);
  filename[strcspn(filename, "\r\n")] = '\0';

  // open file
  FILE *pFile;
  pFile = fopen(filename, "r");
  if (pFile == NULL) {
    fprintf(stderr, "\n-> Could not open file\n");
    return 1;
  }

  // allocate memory for initial 10 entries
  size_t capacity = 10;
  size_t record = 0;
  struct Ride *rides = malloc(capacity * sizeof(struct Ride));
  if (rides == NULL) {
    printf("\n-> Initial memory allocation during import failed!\n");
    fclose(pFile);
    return 1;
  }

  // Read line
  char line[512];

  while (fgets(line, sizeof(line), pFile) != NULL) {
    line[strcspn(line, "\r\n")] = '\0';

    // skip empty lines
    if (line[0] == '\0') continue;

    // Increase capacity when needed
    if (record == capacity) {
      capacity *=2;
      struct Ride *temp = realloc(rides, capacity *sizeof(struct Ride));

      if (temp == NULL) {
        free(rides);
        rides = NULL;
        fclose(pFile);
        return 1;
      }
      rides = temp;
    }

    char *cursor = line;

    snprintf(rides[record].date, sizeof(rides[record].date), "%s", next_field(&cursor));
    snprintf(rides[record].route, sizeof(rides[record].route), "%s", next_field(&cursor));
    char *dist_str = next_field(&cursor);
    rides[record].distance = (dist_str[0] != '\0') ? strtof(dist_str, NULL) : 0.0f;
    char *asc_str = next_field(&cursor);
    rides[record].ascent = (asc_str[0] != '\0') ? strtol(asc_str, NULL, 10) : 0;
    char *desc_str = next_field(&cursor);
    rides[record].descent = (desc_str[0] != '\0') ? strtol(desc_str, NULL, 10) : 0;
    snprintf(rides[record].time, sizeof(rides[record].time), "%s", next_field(&cursor));

    record++;
  }

  fclose(pFile);

  // Insert data read from file into database
  // ----------------------------------------

  for (int i = 0; i < record; i++) {
  // Prepare INSERT statement
    sqlite3_stmt *stmt = NULL;
    const char *sql_insert = "INSERT INTO rides"
                            "(date,route,distance,ascent,descent,time)"
                            "VALUES"
                            "(?, ?, ?, ?, ?, ?);";
    int rc = sqlite3_prepare_v2(db,sql_insert,-1,&stmt,0);
    if (rc != SQLITE_OK) {
      fprintf(stderr, "\n-> Prepare INSERT failed: %s\n", sqlite3_errmsg(db));
      return rc;
    }

    // Bind parameters
      if (sqlite3_bind_text(stmt, 1, rides[i].date, -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 2, rides[i].route, -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_double(stmt, 3, rides[i].distance) != SQLITE_OK ||
        sqlite3_bind_int(stmt, 4, rides[i].ascent) != SQLITE_OK ||
        sqlite3_bind_int(stmt, 5, rides[i].descent) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 6, rides[i].time, -1, SQLITE_TRANSIENT) != SQLITE_OK) {
      fprintf(stderr, "\n-> Bind INSERT failed: %s\n", sqlite3_errmsg(db));
      sqlite3_finalize(stmt);
      return SQLITE_ERROR;
    }

    // Execute insert statement
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
      fprintf(stderr, "\n-> Step INSERT failed: %s\n", sqlite3_errmsg(db));
      sqlite3_finalize(stmt);
      return rc;
    }

    sqlite3_finalize(stmt);
  }

  fprintf(stdout, "\n-> New rides inserted successfully\n");
  free(rides);
  rides = NULL;
  return SQLITE_OK;
}

int export(sqlite3 *db)
{
  // Get filename
  char filename[256];
  printf("\n   Enter filename: " );
  fgets(filename, sizeof(filename), stdin);
  filename[strcspn(filename, "\r\n")] = '\0';

  // open file
  FILE *pFile;
  pFile = fopen(filename, "w");
  if (pFile == NULL) {
    fprintf(stderr, "\n-> Could not open file\n");
    return 1;
  }

  sqlite3_stmt *stmt = NULL;
  const char *sql_select_all = "SELECT * FROM rides;";
  int rc = sqlite3_prepare_v2(db,sql_select_all,-1,&stmt,0);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "\n-> Prepare SELECT all rides failed: %s\n", sqlite3_errmsg(db));
    return rc;
  }

  while (sqlite3_step(stmt) == SQLITE_ROW) {
    fprintf(pFile,
           "%s,%s,%.1f,%d,%d,%s\n",
           sqlite3_column_text(stmt, 1),
           sqlite3_column_text(stmt, 2),
           sqlite3_column_double(stmt, 3),
           sqlite3_column_int(stmt, 4),
           sqlite3_column_int(stmt, 5),
           sqlite3_column_text(stmt, 6)
           );
  }
  printf("\n-> Rides exported to file successfully\n");
  sqlite3_finalize(stmt);
  fclose(pFile);
  return SQLITE_OK;
}


// Get next field when reading a line of the CSV-file
// ---------------------------------------------------------------------
char *next_field(char **str)
{
  if (*str == NULL) {
    return "";
  }
  char *start = *str;
  char *comma = strchr(start, ',');
  if (comma != NULL) {
    *comma = '\0';
    *str = comma + 1;
  }
  else {
    *str = NULL;
  }
  return start;
}


// Clear input buffer
//----------------------------------------------------------------------
void clear_input_buffer(void)
{
  int c;
  while ((c = getchar()) != '\n' && c != EOF);
}
