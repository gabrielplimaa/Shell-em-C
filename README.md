## 🐚 Shell - Sistemas Operacionais
Um interpretador de comandos (shell) simplificado, desenvolvido como atividade para a disciplina de Sistemas Operacionais.
---
## 🚀 Sobre o Projeto
O Shell é um interpretador de comandos capaz de executar processos de forma interativa ou via scripts (modo batch). Ele foi projetado para gerenciar processos usando as chamadas de sistema:
* fork()
* exec()
* wait()
* pipe()
---
## 🛠️ Funcionalidades Implementadas
### ✅ Modos de Operação
* Interativo: Prompt dinâmico (gpl2 seq>) para entrada manual.
* Batch: Execução via arquivo de script contendo uma lista de comandos.
### ✅ Estilos de Execução
* style sequential: Comandos separados por ; rodam um após o outro (padrão).
* style parallel: Comandos separados por ; iniciam simultaneamente.
### ✅ Operadores de Redirecionamento
* > : Sobrescreve arquivo com a saída (stdout).
* >> : Adiciona a saída ao final do arquivo (append).
* < : Lê a entrada (stdin) a partir de um arquivo.
### ✅ Pipes (|)
Conecta a saída de um comando diretamente à entrada de outro.
### ✅ Comandos Internos (Built-ins)
* cd : Altera o diretório de trabalho atual.
* exit : Encerra o shell com segurança.
* style : Alterna entre os modos sequential e parallel.
### ✅ Background Jobs
* Uso do caractere & para rodar comandos sem travar o prompt.
* Comando fg [job_id] para trazer processos de volta ao primeiro plano.
---
## 💻 Como Compilar e Rodar
Certifique-se de estar em um ambiente Unix-like (Linux, macOS ou WSL).
### 1️⃣ Compilação
Utilize o comando make para automatizar o processo via Makefile:
make
### 2️⃣ Execução
🔹 Modo Interativo
./shell
🔹 Modo Batch
./shell batchFile.txt
---
## 📂 Organização dos Arquivos
| Arquivo | Descrição |
| :--- | :--- |
| main.c | Loop principal, tratamento de sinais e modo batch. |
| shell.c | Lógica de parsing, execução de comandos e pipes. |
| Makefile | Script de compilação, limpeza e automação. |
| README.md | Documentação completa do projeto. |
---
## ⚠️ Tratamento de Erros e Casos Especiais
O shell trata as seguintes situações para garantir estabilidade:
* Comandos inexistentes: Exibe mensagem de erro e permanece ativo.
* Erros de arquivo: Encerra caso o batchFile não exista.
* Sintaxe flexível: Suporta múltiplos espaços entre comandos e argumentos.
* Encerramento: Trata corretamente o fim de arquivo (EOF / CTRL+D).
---
## 📝 Exemplos de Teste
* 🔹 Execução Sequencial: ls ; date ; pwd
* 🔹 Execução Paralela: style parallel ; sleep 5 ; ls
* 🔹 Redirecionamento com Pipe: cat lista.txt | sort > lista_ordenada.txt
* 🔹 Background: sleep 10 &
---
## 👤 Autor
Desenvolvido por Gabriel Lima como parte dos requisitos da disciplina de Sistemas Operacionais.