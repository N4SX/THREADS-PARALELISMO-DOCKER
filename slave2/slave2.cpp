#include <iostream>
#include <string>
#include <cctype>
#include "httplib.h"

// Função para contar números
int count_numbers(const std::string &text)
{
    int count = 0;
    for (char c : text)
    {
        if (std::isdigit(c))
        {
            count++;
        }
    }
    return count;
}

int main()
{
    httplib::Server svr;

    // Endpoint de saúde
    svr.Get("/health", [](const httplib::Request &req, httplib::Response &res)
            { res.set_content("OK", "text/plain"); });

    // Endpoint que recebe o texto e retorna a contagem de números
    svr.Post("/numeros", [](const httplib::Request &req, httplib::Response &res)
             {
         if (req.is_multipart_form_data()) {
             res.status = 400;
             res.set_content("Bad Request: expected plain text", "text/plain");
             return;
        }
        
        int number_count = count_numbers(req.body);
        std::string json_response = "{\"numeros\": " + std::to_string(number_count) + "}";
        
        res.set_content(json_response, "application/json");
        std::cout << "Processado requisicao /numeros. Total de numeros: " << number_count << std::endl; });

    std::cout << "Escravo 2 (numeros) executando na porta 8082..." << std::endl;
    svr.listen("0.0.0.0", 8082);

    return 0;
}