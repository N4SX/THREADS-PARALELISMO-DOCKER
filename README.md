# Projeto Acadêmico – Sistemas Distribuídos com Docker

Este projeto foi desenvolvido como parte da disciplina de **Sistemas Distribuídos**, com o objetivo de **modelar, implementar e simular a comunicação entre processos distribuídos**.  

A implementação é feita em **C++**, utilizando o paradigma **cliente-servidor**, com um **processo mestre (master)** responsável por coordenar dois **processos escravos (slaves)**. Toda a comunicação é orquestrada com **Docker** e **docker-compose**, proporcionando reprodutibilidade e isolamento do ambiente.

---

## Objetivos Acadêmicos

- Compreender os conceitos fundamentais de **arquiteturas distribuídas**.  
- Implementar comunicação entre processos distribuídos.  
- Utilizar **Docker** para criar ambientes de simulação controlados.  
- Analisar o comportamento de um sistema mestre-escravo em rede.  

---

## Estrutura do Projeto

```
.
├── client.cpp         # Código do cliente
├── master.cpp         # Código do processo mestre
├── slave1.cpp         # Código do escravo 1
├── slave2.cpp         # Código do escravo 2
├── docker-compose.yml # Arquivo de orquestração dos serviços
```

---

## Tecnologias Utilizadas

- **C++** → Linguagem de programação utilizada para implementar os processos.  
- **Docker** → Ferramenta de containerização para garantir reprodutibilidade.  
- **docker-compose** → Orquestração dos contêineres cliente, mestre e escravos.  

---

## Como Executar

1. **Instale o Docker e o docker-compose**  
   - [Guia oficial de instalação do Docker](https://docs.docker.com/get-docker/)  
   - [Guia oficial do docker-compose](https://docs.docker.com/compose/install/)  

2. **Clone o repositório**  
   ```bash
   git clone https://github.com/seu-usuario/seu-repositorio.git
   cd seu-repositorio
   ```

3. **Compile e inicie os contêineres**  
   ```bash
   sudo docker-compose up --build
   ```

4. **Acompanhe a execução**  
   ```bash
   sudo docker-compose logs -f
   ```

---

## Funcionamento do Sistema

1. O **cliente** envia uma solicitação para o **mestre**.  
2. O **mestre** recebe a requisição e distribui subtarefas para os **escravos (slave1 e slave2)**.  
3. Os escravos processam as tarefas e enviam as respostas de volta ao mestre.  
4. O **mestre** agrega os resultados e responde ao cliente.  

Esse modelo segue o padrão **mestre-escravo**, um dos paradigmas clássicos em **Sistemas Distribuídos**.

---



## Experimentos e Possíveis Extensões

Este projeto pode ser utilizado como base para experimentos acadêmicos, como:  
- Medição de **tempo de resposta** em diferentes cenários.  
- Análise de **desempenho com múltiplos escravos**.  
- Estudo de **falhas em processos distribuídos**.  
- Extensão para topologias mais complexas (anéis, árvores, grafos).  

---

## Desenvolvedores:

- James Sousa.  
- David Natan.  
- Vanderlei Carvalho.  
    

---


