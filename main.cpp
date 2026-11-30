#include <iostream>
#include <string>
#include "sqlite3.h"

static int trackCallback(void *data, int argc, char **argv, char **azColName) {
	if (argc > 0 && argv[0] != nullptr) {
		std::cout << argv[0] << "\n";
	}
	return 0;
}

static int albumCallback(void *data, int argc, char **argv, char **azColName) {
	sqlite3* db = static_cast<sqlite3*>(data);

	std::string albumId = argv[0] ? argv[0] : "";
	std::string albumName = argv[1] ? argv[1] : "";
	std::string artistName = argv[2] ? argv[2] : "";

	std::cout << "AlbumId: " << albumId << "\n";
	std::cout << "Album Name: " << albumName << "\n";
	std::cout << "Artist Name: " << artistName << "\n";
	std::cout << "Tracks:\n";

	std::string trackQuery = "SELECT Name FROM tracks WHERE AlbumId = " + albumId + " ORDER BY TrackId ASC;";
	char* errMsg = nullptr;

	int rc = sqlite3_exec(db, trackQuery.c_str(), trackCallback, nullptr, &errMsg);
	if (rc != SQLITE_OK) {
	std::cerr << "SQL error (tracks): " << errMsg << "\n";
	sqlite3_free(errMsg);
	}

	std::cout << "\n"; 
	return 0;
}



int main()
{
	sqlite3 *db = nullptr;
	const char* dbPath = "chinook.db";

	int rc = sqlite3_open(dbPath, &db);
	if (rc != SQLITE_OK) {
		std::cerr << "Error in connection: " << sqlite3_errmsg(db) << std::endl;
		if (db != nullptr) {
			sqlite3_close(db);
		}
		return 1;
	}


	std::cout << "Database opened successfully\n";

	const char* albumQuery = 
	"SELECT albums.AlbumId, albums.Title, artists.Name "
	"FROM albums "
	"JOIN artists ON albums.ArtistId = artists.ArtistId "
	"ORDER BY albums.AlbumId ASC;";

	char* errMsg = nullptr;

	rc = sqlite3_exec(db, albumQuery, albumCallback, db, &errMsg);
	if (rc != SQLITE_OK) {
		std::cerr << "SQL error (albums): " << errMsg << "\n";
		sqlite3_free(errMsg);
	}

	sqlite3_close(db);

	return 0;
}
