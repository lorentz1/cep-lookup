#include "database.h"
#include <iostream>

Database::Database(const std::string& path) : db_path(path) {}
Database::~Database() {}

bool Database::inicializar()
{
	sqlite3* db;
	int rc = sqlite3_open(db_path.c_str(), &db);
	if (rc != SQLITE_OK)
	{
		std::cerr << "Cannot open database: " << sqlite3_errmsg(db) << std::endl;
		return false;
	}
	const char* sql_create_table =
		"CREATE TABLE IF NOT EXISTS ceps ("
		"id INTEGER PRIMARY KEY AUTOINCREMENT, "
		"cep TEXT UNIQUE, "
		"localidade TEXT, "
		"estado TEXT, "
		"ddd TEXT);";
	rc = sqlite3_exec(db, sql_create_table, 0, 0, 0);
	sqlite3_close(db);
	if (rc != SQLITE_OK)
	{
		std::cerr << "Failed to create table: " << sqlite3_errmsg(db) << std::endl;
		return false;
	}
	std::cout << "Database initialized successfully." << std::endl;
	return true;
}

bool Database::inserirCep(const std::string& cep, const std::string& localidade, const std::string& estado, const std::string& ddd)
{
	if(cepExiste(cep))
	{
		std::cout << "CEP already exists in the database." << std::endl;
		return false;
	}
	sqlite3* db;
	sqlite3_stmt* stmt;
	bool sucesso = false;
	int rc = sqlite3_open(db_path.c_str(), &db);
	if (rc != SQLITE_OK)
	{
		std::cerr << "Cannot open database: " << sqlite3_errmsg(db) << std::endl;
		return false;
	}
	const char* sql_insert = "INSERT INTO ceps (cep, localidade, estado, ddd) VALUES (?, ?, ?, ?);";
	rc = sqlite3_prepare_v2(db, sql_insert, -1, &stmt, 0);

	if (rc != SQLITE_OK)
	{
		std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << std::endl;
		sqlite3_close(db);
		return false;
	} else
	{
		sqlite3_bind_text(stmt, 1, cep.c_str(), -1, SQLITE_TRANSIENT);
		sqlite3_bind_text(stmt, 2, localidade.c_str(), -1, SQLITE_TRANSIENT);
		sqlite3_bind_text(stmt, 3, estado.c_str(), -1, SQLITE_TRANSIENT);
		sqlite3_bind_text(stmt, 4, ddd.c_str(), -1, SQLITE_TRANSIENT);

		rc = sqlite3_step(stmt);
		if  (rc == SQLITE_DONE)
		{
			sucesso = true;
			std::cout << "CEP inserted successfully." << std::endl;
		} else
		{
			std::cerr << "Failed to insert CEP: " << sqlite3_errmsg(db) << std::endl;
		}
		sqlite3_finalize(stmt);
		sqlite3_close(db);
		return sucesso;

	}
}
bool Database::cepExiste(const std::string& cep)
{
	sqlite3* db;
	sqlite3_stmt* stmt;
	bool existe = false;
	int rc = sqlite3_open(db_path.c_str(), &db);
	if (rc != SQLITE_OK)
	{
		std::cerr << "Cannot open database: " << sqlite3_errmsg(db) << std::endl;
		return false;
	}
	const char* sql_query = "SELECT 1 FROM ceps WHERE cep = ?";
	rc = sqlite3_prepare_v2(db, sql_query, -1, &stmt, 0);
	if (rc == SQLITE_OK)
	{
		sqlite3_bind_text(stmt, 1, cep.c_str(), -1, SQLITE_TRANSIENT);
		rc = sqlite3_step(stmt);
		if(rc == SQLITE_ROW)
		{
			int count = sqlite3_column_int(stmt, 0);
			existe = (count > 0);
		}
	} else
	{
		std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << std::endl;
	}
	sqlite3_finalize(stmt);
	sqlite3_close(db);
	return existe;

}