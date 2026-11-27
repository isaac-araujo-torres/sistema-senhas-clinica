# Sistema de Gerenciamento de Senhas de Atendimento Clínico

## Objetivo

O projeto tem como objetivo desenvolver um sistema em linguagem C para organizar as filas de atendimento de uma clínica, realizando o cadastro de pacientes, classificação por prioridade e controle das chamadas.

## Funcionalidades

- Cadastro de pacientes.
- Classificação automática em Normal, Preferencial e Urgente.
- Geração de senhas sequenciais.
- Controle de filas por prioridade.
- Consulta da próxima senha.
- Chamada de pacientes.
- Finalização de atendimentos.
- Painel com as senhas aguardando e quantidade de pacientes por categoria.
- Validação dos dados informados.

## Regras de classificação

- **Normal:** pacientes sem condições de prioridade.
- **Preferencial:** gestantes, lactantes, pessoas com necessidades especiais, pessoas com obesidade, mulheres com 60 anos ou mais e homens com 65 anos ou mais.
- **Urgente:** pacientes com idade superior a 80 anos.

A prioridade de chamada segue a ordem: Urgente, Preferencial e Normal.

Dentro de cada categoria, é respeitada a ordem de cadastro (FIFO).

## Tecnologias utilizadas

- Linguagem C.
- Compilador GCC.
- OnlineGDB para testes e execução.

## Como compilar e executar

Com o compilador GCC instalado, utilize:

```bash
gcc main.c -o sistema
```

Para executar no Windows:

```bash
sistema.exe
```

Também é possível executar o código pelo OnlineGDB, selecionando a linguagem C e clicando em Run.

## Funções implementadas

- `lerInteiro()`: realiza a leitura e validação de números.
- `classificarPaciente()`: identifica a categoria do paciente.
- `gerarSenha()`: gera a senha sequencial.
- `cadastrarPaciente()`: realiza o cadastro.
- `proximoPaciente()`: identifica o próximo paciente da fila.
- `consultarProximo()`: consulta a próxima senha.
- `chamarPaciente()`: registra a chamada.
- `finalizarAtendimento()`: finaliza o atendimento.
- `mostrarPainel()`: apresenta o painel da clínica.
- `menu()`: controla as opções do sistema.
- `main()`: inicia o programa.

## Exemplo de utilização

Cadastro de pacientes:

| Paciente | Idade | Senha |
|---|---:|---|
| Homem | 30 | N001 |
| Mulher | 65 | P001 |
| Homem | 85 | U001 |

Ordem de chamada:

1. U001 - Urgente.
2. P001 - Preferencial.
3. N001 - Normal.

## Autor

Projeto acadêmico desenvolvido para avaliação da disciplina de programação em linguagem C.