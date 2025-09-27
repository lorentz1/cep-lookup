#include "http_client.h"
#include <iostream>


Httpclient::Httpclient()
{
	curl = curl_easy_init();
	if (!curl)
	{
		std::cerr << "Failed to initialize CURL" << std::endl;
	}
}

Httpclient::~Httpclient()
{
	if (curl)
	{
		curl_easy_cleanup(curl);
	}
}

size_t Httpclient::WriteCallback(void* contents, size_t size, size_t nmemb, std::string* userp)
{
	size_t totalSize = size * nmemb;
	std::string* buffer = static_cast<std::string*>(userp);
	buffer->append(static_cast<char*>(contents), totalSize);
	return totalSize;
}

std::string Httpclient::buscarCep(const std::string& cep)
{
	std::string url = "https://viacep.com.br/ws/" + cep + "/json/";
	std::string response;
	curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
	curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
	curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
	CURLcode res = curl_easy_perform(curl);

	if (res != CURLE_OK)
	{
		std::cerr << "CURL request failed: " << curl_easy_strerror(res) << std::endl;
		return "";
	}
	long response_code{0};
	curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
	if (response_code != 200)
	{
		std::cerr << "HTTP falhou";
		return "";
	}
	return response;
}