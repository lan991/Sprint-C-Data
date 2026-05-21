# Sistema de Fila de Atendimento - Blua / Care Plus

Projeto da disciplina de Estrutura de Dados. A ideia foi simular como funcionaria a fila de atendimento remoto de uma plataforma de saúde tipo o Blua (da Care Plus), usando listas encadeadas do zero, sem biblioteca nenhuma pronta.

---

## O que o sistema faz

- Fila normal de pacientes esperando atendimento
- Fila de emergência que sempre passa na frente
- Histórico dos últimos atendimentos (usando pilha)
- Cancelamento de paciente e opção de desfazer

---

## Como compilar e rodar

Você precisa ter o GCC instalado. No Linux/Mac:

```bash
gcc -o sistema main.c
./sistema
```

No Windows com MinGW:

```bash
gcc -o sistema.exe main.c
sistema.exe
```

Também funciona direto no [OnlineGDB](https://www.onlinegdb.com/online_c_compiler) — só colar o código e clicar em Run.

---

## Estruturas usadas

**Fila (FIFO)** — usada pra fila normal e pra fila de emergência  
Paciente entra por trás e sai pela frente. Quem chegou primeiro é atendido primeiro.

**Pilha (LIFO)** — usada no histórico e nos cancelamentos  
O último atendimento aparece primeiro no histórico. O último cancelamento é o que pode ser desfeito.

Ambas foram implementadas com lista encadeada manualmente. Sem `queue.h`, sem `stack` de biblioteca.

---

## Menu do sistema

```
1 - Adicionar paciente normal
2 - Adicionar emergência
3 - Atender próximo paciente
4 - Mostrar filas
5 - Mostrar histórico
6 - Cancelar último paciente (normal)
7 - Desfazer cancelamento
0 - Sair
```

---

## Estrutura do projeto

```
projeto_blua/
├── main.c          -> código principal, tudo em um arquivo
├── README.md       -> esse aqui
└── relatorio.txt   -> relatório técnico da disciplina
```

---

## Observações

- O código tem 3 cenários de demonstração que rodam automaticamente antes do menu. Isso é pra mostrar que o sistema funciona mesmo antes de qualquer interação.
- Toda alocação de memória é feita com `malloc` e liberada com `free` antes de sair.
- Compilou sem warnings com `gcc -Wall`.

---

Feito como trabalho acadêmico. Qualquer dúvida é só olhar os comentários no código.
