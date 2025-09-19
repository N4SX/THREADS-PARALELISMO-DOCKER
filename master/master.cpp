#include <iostream>
#include <string>
#include <future> // Para std::async
#include "httplib.h"
#include "json.hpp" // Para manipulação de JSON (sugestão)

// Para usar nlohmann/json, baixe o arquivo json.hpp e coloque na pasta master/
// ou use outra biblioteca de sua preferência para montar o JSON.

using json = nlohmann::json;

// Função para comunicar com um escravo
std::string contact_slave(const std::string &host, int port, const std::string &endpoint, const std::string &body)
{
    httplib::Client cli(host, port);

    // 1. Verifica a saúde do escravo
    auto health_res = cli.Get("/health");
    if (!health_res || health_res->status != 200)
    {
        std::cerr << "Erro: Escravo em " << host << ":" << port << " nao esta disponivel." << std::endl;
        return "";
    }

    // 2. Envia os dados para processamento
    auto res = cli.Post(endpoint.c_str(), body, "text/plain");
    if (res && res->status == 200)
    {
        return res->body;
    }

    return "";
}

int main()
{
    httplib::Server svr;

    svr.Post("/upload", [&](const httplib::Request &req, httplib::Response &res)
             {
        std::string file_content = req.body;
        std::cout << "Mestre recebeu um arquivo com " << file_content.length() << " bytes." << std::endl;

        // Dispara duas threads em paralelo para comunicar com os escravos
        auto future_letras = std::async(std::launch::async, contact_slave, "slave1", 8081, "/letras", file_content);
        auto future_numeros = std::async(std::launch::async, contact_slave, "slave2", 8082, "/numeros", file_content);

        // Aguarda e obtém os resultados
        std::string letras_result_str = future_letras.get();
        std::string numeros_result_str = future_numeros.get();

        if (letras_result_str.empty() || numeros_result_str.empty()) {
            res.status = 503; // Service Unavailable
            res.set_content("{\"error\": \"Um ou mais escravos falharam em processar a requisicao.\"}", "application/json");
            return;
        }

        // Combina as respostas em um único JSON
        json letras_json = json::parse(letras_result_str);
        json numeros_json = json::parse(numeros_result_str);

        json consolidated_response;
        consolidated_response["quantidade_letras"] = letras_json["letras"];
        consolidated_response["quantidade_numeros"] = numeros_json["numeros"];

        res.set_content(consolidated_response.dump(4), "application/json");
        std::cout << "Resultados consolidados e enviados ao cliente." << std::endl; });

    std::cout << "Servidor Mestre executando na porta 8080..." << std::endl;
    svr.listen("0.0.0.0", 8080);

    return 0;
}