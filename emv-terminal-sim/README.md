# EMV Terminal Simulator

Simulador de terminal EMV desenvolvido em **C++17**, executado via linha de comando, com arquitetura modular e fluxo transacional mockado.

O projeto foi criado com foco em **estudo**, **portfólio técnico** e **evolução arquitetural**, simulando etapas centrais de um terminal de pagamento: leitura de cartão virtual, seleção de aplicação, análise de risco e formatação do resultado da transação.

## Visão Geral

O simulador executa um fluxo simplificado, porém organizado de forma próxima a um terminal real:

1. inicializa o terminal
2. conecta a leitora mockada
3. solicita o valor da transação
4. aguarda a seleção de um cartão virtual
5. permite a seleção da aplicação disponível no cartão
6. executa a análise de risco
7. exibe o resultado final formatado

Este projeto é pessoal e não depende de PMS ou infraestrutura corporativa. A base foi desenhada para permitir futura integração com leitora física sem acoplar o fluxo principal à implementação da leitora.

## Objetivos

- simular o fluxo básico de uma transação EMV
- demonstrar organização modular em C++
- isolar responsabilidades por domínio
- permitir evolução incremental do projeto
- servir como base para futuras integrações com hardware, TLV e regras adicionais

## Estado Atual

Atualmente o projeto entrega um MVP funcional com os seguintes componentes:

- `MockReader`
- `TransactionEngine`
- `CardProfile`
- `RiskEngine`
- `Logger`
- `Formatter`
- `TransactionState`
- `TransactionContext`

## Estrutura do Projeto

```text
emv-terminal-sim/
├── CMakeLists.txt
├── README.md
├── include/
│   ├── card/
│   │   └── card_profile.hpp
│   ├── log/
│   │   └── logger.hpp
│   ├── output/
│   │   └── formatter.hpp
│   ├── reader/
│   │   ├── ireader.hpp
│   │   └── mock_reader.hpp
│   ├── risk/
│   │   └── risk_engine.hpp
│   └── transaction/
│       ├── transaction_engine.hpp
│       └── transaction_types.hpp
└── src/
    ├── main.cpp
    ├── log/
    │   └── logger.cpp
    ├── output/
    │   └── formatter.cpp
    ├── reader/
    │   └── mock_reader.cpp
    ├── risk/
    │   └── risk_engine.cpp
    └── transaction/
        └── transaction_engine.cpp
```

## Componentes

### `IReader`

Interface de abstração da leitora. Define o contrato necessário para desacoplar o fluxo transacional da origem dos dados do cartão.

Implementação atual:

- `MockReader`

Extensão futura sugerida:

- `IdTechReader`

### `MockReader`

Implementação mockada da leitora, responsável por simular a interação com cartões sem dependência de hardware físico.

Responsabilidades:

- conectar e desconectar a leitora virtual
- aguardar o cartão
- disponibilizar cartões mockados
- permitir a seleção manual do cartão

Cenários atualmente carregados:

- Mastercard com múltiplas aplicações
- Visa expirada
- Elo bloqueado

### `CardProfile`

Estrutura que representa o perfil de um cartão virtual utilizado na simulação.

Dados principais:

- PAN
- PAN mascarado
- validade
- nome do portador
- bandeira
- status do cartão
- lista de aplicações disponíveis

### `TransactionEngine`

Motor principal da transação. É o responsável por orquestrar o ciclo completo da operação.

Responsabilidades:

- iniciar a transação
- capturar o valor informado
- aguardar o cartão
- ler os dados do cartão
- permitir a seleção da aplicação
- aplicar as regras de risco
- gerar o resultado final

### `TransactionState`

Enumeração que representa os estados possíveis da transação.

Estados atuais:

- `Idle`
- `WaitingForCard`
- `CardDetected`
- `ApplicationSelection`
- `RiskAnalysis`
- `Completed`
- `Failed`

### `TransactionContext`

Estrutura que mantém o contexto transacional durante a execução.

Informações armazenadas:

- valor
- cartão selecionado
- aplicação escolhida
- AID selecionado
- resultado da análise de risco
- estado atual da transação

### `RiskEngine`

Módulo responsável por aplicar as regras básicas de decisão transacional.

Regras atuais:

- negar cartão bloqueado
- negar cartão expirado
- retornar erro para valor inválido
- direcionar para `GoOnline` quando o valor ultrapassa o limite offline
- aprovar offline quando o cenário é válido

### `Logger`

Sistema simples de logging com timestamp e nível de severidade.

Níveis implementados:

- `DEBUG`
- `INFO`
- `WARN`
- `ERROR`

Exemplo:

```text
[2026-03-28 17:52:06] [DEBUG] Selected application: Mastercard Debit (A0000000043060)
```

### `Formatter`

Componente responsável por montar a saída final apresentada ao operador.

Campos exibidos:

- bandeira
- cartão mascarado
- portador
- aplicação
- valor
- status
- código de autorização
- motivo da decisão

## Fluxo da Transação

O fluxo atualmente implementado segue a sequência abaixo:

1. inicialização do terminal
2. conexão da leitora mockada
3. entrada do valor
4. espera por cartão virtual
5. seleção do cartão
6. leitura dos dados
7. seleção da aplicação
8. análise de risco
9. exibição do resultado
10. desconexão da leitora
11. encerramento do terminal

## Exemplo de Execução

```text
[2026-03-28 17:51:37] [INFO] Initializing EMV Terminal Simulator
[2026-03-28 17:51:37] [INFO] Mock reader connected
[2026-03-28 17:51:37] [INFO] Starting transaction
Enter amount: 23.40
[2026-03-28 17:51:47] [INFO] Waiting for virtual card...
[2026-03-28 17:51:47] [INFO] Card detected

Available mock cards:
  1. Mastercard - 5555********1111 - JOAO SILVA
  2. Visa - 4111********1111 - MARIA SOUZA
  3. Elo - 5066********5678 - CLIENTE TESTE
Select a card: 1

[2026-03-28 17:52:00] [INFO] Virtual card selected
[2026-03-28 17:52:00] [INFO] Reading card data

Available applications:
  1. Mastercard Credit [A0000000041010]
  2. Mastercard Debit [A0000000043060]
Select application: 2

[2026-03-28 17:52:06] [DEBUG] Selected application: Mastercard Debit (A0000000043060)
[2026-03-28 17:52:06] [INFO] Applying risk rules

======== TRANSACTION RESULT ========
Brand       : Mastercard
Card        : 5555********1111
Holder      : JOAO SILVA
Application : Mastercard Debit
Amount      : 23.40
Status      : APPROVED
Auth Code   : 00
Reason      : Approved offline
====================================

[2026-03-28 17:52:06] [INFO] Mock reader disconnected
[2026-03-28 17:52:06] [INFO] Terminal shutdown
```

## Requisitos

Para compilar e executar o projeto, sao necessarios:

- CMake 3.16 ou superior
- compilador com suporte a C++17

Toolchains compativeis:

- `clang++`
- `g++`
- `MSVC`

## Build

Na raiz do projeto, execute:

```bash
cmake -S . -B build
cmake --build build
```

## Execucao

Apos a compilacao, execute:

```bash
./build/emv-terminal-sim
```

Se for necessario localizar o binario gerado:

```bash
find build -type f | grep emv-terminal-sim
```

## Exemplo Completo de Uso

```bash
cmake -S . -B build
cmake --build build
./build/emv-terminal-sim
```

## Entregas Atuais

### MVP funcional

- arquitetura modular
- abstracao de leitora
- cartoes mockados
- multiplas aplicacoes por cartao
- selecao de aplicacao
- regras de risco
- logs com timestamp
- formatacao do resultado transacional
- tratamento de entrada invalida

### Evolucao arquitetural

- criacao de `TransactionState`
- criacao de `TransactionContext`
- fluxo transacional orientado a estado
- separacao mais clara entre dados e execucao

## Decisoes de Design

### Independencia de ambiente corporativo

O projeto foi construido sem dependencia de PMS ou infraestrutura corporativa, preservando autonomia tecnica e foco em portfolio.

### Leitora desacoplada

O uso de `IReader` permite trocar a origem dos dados do cartao sem alterar o fluxo principal da transacao.

### Arquitetura antes da expansao funcional

Antes de adicionar recursos como TLV, configuracao, recibo ou integracao com hardware, a base do projeto foi estruturada com modulos claros e responsabilidades bem definidas.

### Evolucao incremental

O projeto foi pensado para crescer com baixo acoplamento e sem exigir refatoracoes destrutivas a cada nova funcionalidade.

## Proximas Evolucoes

### Curto prazo

- `receipt_generator`
- `terminal_config`
- informacoes do estabelecimento
- melhoria da apresentacao do resultado transacional

### Medio prazo

- `tlv_parser`
- dados TLV mockados por cartao
- exibicao tecnica de tags EMV

### Longo prazo

- `IdTechReader`
- modo hibrido com hardware real
- testes unitarios
- arquivos JSON para cartoes e configuracoes
- persistencia de logs em arquivo

## Roadmap Tecnico

### V1

- CLI funcional
- mock reader
- risk engine
- logger
- formatter

### V2

- transaction state machine
- transaction context
- fluxo transacional mais estruturado

### V3

- TLV parser
- terminal config
- receipt generator

### V4

- adapter opcional para IDTech
- testes automatizados
- cenarios avancados

## Visao de Portfolio

Este projeto foi desenhado para demonstrar conhecimento pratico em:

- C++ moderno
- arquitetura modular
- modelagem de fluxo transacional
- abstracao de hardware
- sistemas de pagamento
- conceitos inspirados em EMV
- design evolutivo orientado a portfolio

### Descricao sugerida para curriculo ou GitHub

> Desenvolvi um simulador de terminal EMV em C++ com arquitetura modular, incluindo abstracao de leitora, selecao de aplicacao, regras de risco, logging estruturado e fluxo transacional orientado a estados. O projeto foi desenhado para suportar operacao mockada e futura integracao opcional com leitora fisica.

## Autor

**Leandro Pinheiro Leite**

Projeto pessoal voltado para estudo, portfolio e evolucao tecnica em solucoes de pagamento e sistemas EMV.
