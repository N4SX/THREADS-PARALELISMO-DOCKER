#include <iostream>  // Para imprimir no console (cout, cerr).
#include <string>    // Para usar o tipo std::string.
#include <fstream>   // Para ler arquivos (ifstream).
#include <streambuf> // Usado para ler o arquivo inteiro de uma só vez.
#include "httplib.h" // Biblioteca para fazer a requisição HTTP.

int main(int argc, char **argv)
{
    // Verifica se o usuário forneceu exatamente 2 argumentos: o IP do servidor e o caminho do arquivo.
    if (argc != 3)
    {
        // Se não, mostra como usar o programa e encerra com erro.
        std::cerr << "Uso: " << argv[0] << " <ip_do_mestre> <caminho_do_arquivo.txt>" << std::endl;
        return 1; // Retorna 1 para indicar erro.
    }

    // --- Armazenamento dos Argumentos ---
    // Guarda os argumentos em variáveis do tipo string para facilitar o uso.
    std::string master_ip = argv[1];
    std::string file_path = argv[2];

    // --- Leitura do Arquivo ---
    // Tenta abrir o arquivo para leitura.
    std::ifstream file(file_path);
    if (!file) // Se a abertura falhar...
    {
        // ...informa o erro e encerra.
        std::cerr << "Erro: Nao foi possivel abrir o arquivo " << file_path << std::endl;
        return 1;
    }
    // Lê todo o conteúdo do arquivo para dentro da string 'file_content'.
    std::string file_content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

    // --- Envio da Requisição HTTP ---
    // Cria um cliente HTTP que se conectará ao IP e porta especificados (8081).
    httplib::Client cli(master_ip, 8081);
    std::cout << "Enviando arquivo para o Mestre em " << master_ip << ":8081..." << std::endl;

    // Envia o conteúdo do arquivo via POST para o endpoint "/upload".
    // O tipo de conteúdo é definido como texto plano ("text/plain").
    auto res = cli.Post("/upload", file_content, "text/plain");

    // --- Tratamento da Resposta ---
    // Verifica se a requisição foi enviada e uma resposta foi recebida com sucesso.
    if (res)
    {
        // Se sim, imprime o corpo (conteúdo) e o status da resposta do servidor.
        std::cout << "\n--- Resultado Recebido do Mestre ---\n"
                  << std::endl;
        std::cout << res->body << std::endl;
        std::cout << "\nStatus da Resposta: " << res->status << std::endl;
    }
    else // Se ocorreu um erro na comunicação...
    {
        // ...informa qual foi o erro de conexão e encerra.
        auto err = res.error();
        std::cerr << "Erro na comunicacao com o Mestre: " << httplib::to_string(err) << std::endl;
        return 1;
    }

    return 0;
}