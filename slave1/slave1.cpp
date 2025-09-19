#include <iostream>
#include <string>
#include <cctype>
#include "httplib.h"

// Função para contar letras
int count_letters(const std::string &text)
{
    int count = 0;
    for (char c : text)
    {
        if (std::isalpha(c))
        {
            count++;
        }
    }
    return count;
}

int main()
{
    httplib::Server svr;

    // Endpoint de saúde para o Mestre verificar se o escravo está ativo
    svr.Get("/health", [](const httplib::Request &req, httplib::Response &res)
            { res.set_content("OK", "text/plain"); });

    // Endpoint que recebe o texto e retorna a contagem de letras
    svr.Post("/letras", [](const httplib::Request &req, httplib::Response &res)
             {
        if (req.is_multipart_form_data()) {
             res.status = 400;
             res.set_content("Bad Request: expected plain text", "text/plain");
             return;
        }
        
        int letter_count = count_letters(req.body);
        std::string json_response = "{\"letras\": " + std::to_string(letter_count) + "}";
        
        res.set_content(json_response, "application/json");
        std::cout << "Processado requisicao /letras. Total de letras: " << letter_count << std::endl; });

    std::cout << "Escravo 1 (letras) executando na porta 8081..." << std::endl;
    svr.listen("0.0.0.0", 8081);

    return 0;
}