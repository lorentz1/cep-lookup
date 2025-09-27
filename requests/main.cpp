
#include <iostream>
#include "http_client.h"
#include "json_parser.h"
#include "database.h"

int main()
{
	Database db;
	db.inicializar();
	Httpclient client;
	std::string resposta = client.buscarCep("38200018");
	DadosCep dados = parseJson(resposta);
	db.inserirCep(dados.cep, dados.localidade, dados.estado, dados.ddd);
	return 0;
}
