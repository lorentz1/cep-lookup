#pragma once
#include <string>
#include <sqlite3.h>
class Database
{
private:
	std::string db_path;
public:
	Database(const std::string& path = "ceps.db");
	~Database();
	bool inserirCep(const std::string& cep, const std::string& localidade, const std::string& estado, const std::string& ddd);

	bool inicializar();
	bool cepExiste(const std::string& cep);
};