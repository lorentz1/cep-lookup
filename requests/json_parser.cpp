#include "json_parser.h"
using json = nlohmann::json;

DadosCep parseJson(const std::string& jsonstring)
{
	DadosCep dados;
	try
	{
		json j_data = json::parse(jsonstring);
		dados.cep = j_data.value("cep", "");
		dados.localidade = j_data.value("localidade", "");
		dados.estado = j_data.value("uf", "");
		dados.ddd = j_data.value("ddd", "");
		return dados;
	}catch(const json::parse_error& e)
	{
		return DadosCep{};
	}
}