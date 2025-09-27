#pragma once
#include <string>
#include <curl/curl.h>
class Httpclient
{
private:
	CURL* curl;
public:
	Httpclient();
	~Httpclient();
	static size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* userp);
	std::string buscarCep(const std::string& cep);
};