#pragma once
#include <nlohmann/json.hpp>
#include "dados_cep.h"

DadosCep parseJson(const std::string& jsonString);
