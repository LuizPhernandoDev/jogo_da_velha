# 🎮 Jogo da Velha em C

![Linguagem](https://img.shields.io/badge/linguagem-C-00599C?logo=c&logoColor=white)
![Plataforma](https://img.shields.io/badge/plataforma-Windows-0078D6?logo=windows&logoColor=white)
![Status](https://img.shields.io/badge/status-em%20evolução-yellow)

Jogo da velha para **dois jogadores**, feito em C e executado no terminal. Vai além do básico: tem **cadastro de usuários**, **partidas em melhor de 3, 5 ou 7**, **sorteio de quem começa com dado**, **placar** e **histórico de partidas salvo em arquivo**.

Projeto desenvolvido para praticar e consolidar os conteúdos do meu repositório [Aprendendo-C](https://github.com/LuizPhernandoDev/Aprendendo-C).

<!-- Adicione aqui um print ou GIF do jogo rodando: -->
<!-- ![Demonstração](docs/demo.gif) -->

## ✨ Funcionalidades

- **Menu principal** com três opções: novo jogo, cadastrar usuário e ver histórico
- **Cadastro de jogadores** com validação (nome de até 9 caracteres, sem repetir nomes)
- **Seleção de jogadores** em lista paginada (5 por página, navegação com `<` e `>`)
- **Modos de partida:** melhor de 3, 5 ou 7 rodadas
- **Dado para decidir quem começa:** o maior número escolhe entre `X` e `O` (em caso de empate, o dado é jogado de novo)
- **Interface colorida:** `X` em vermelho e `O` em azul, usando códigos ANSI
- **Destaque da linha vencedora** no tabuleiro ao final de cada rodada
- **Placar** atualizado a cada rodada e **placar final** ao fim da partida
- **Histórico de partidas** salvo em arquivo, com dois tipos de consulta:
  - *Personalizada:* confrontos entre dois jogadores específicos
  - *Pessoal:* todas as partidas de um jogador
- **Tratamento de empate** ("velha") e validação de entradas inválidas

## 🕹️ Como jogar

1. No menu, escolha **`2` – Cadastrar usuário** e cadastre pelo menos **dois jogadores**.
2. Escolha **`1` – Novo jogo** e selecione os dois jogadores na lista.
3. Escolha o formato: melhor de **3**, **5** ou **7**.
4. Cada jogador gira o dado. Quem tirar o maior número escolhe `X` ou `O` e começa.
5. Na sua vez, digite o número da posição (de `1` a `9`) e pressione **Enter**.
6. Quem fizer a maioria das rodadas vence a partida. Quem perde uma rodada começa a próxima.

As posições do tabuleiro são numeradas assim:

```
 1 │ 2 │ 3
───┼───┼───
 4 │ 5 │ 6
───┼───┼───
 7 │ 8 │ 9
```

> Nos menus, digite a opção e pressione **Enter**. Use **`V`** para voltar ao menu.

## 📂 Estrutura do projeto

```
jogo_da_velha/
├── main.c            # Fluxo principal: menus, partidas, histórico e gravação em arquivo
├── jogovelha.c       # Implementação das funções (telas, tabuleiro, vitória, placar)
├── jogovelha.h       # Protótipos das funções
└── dados/            # Criada automaticamente na primeira execução
    ├── usuarios.txt  # Lista de jogadores cadastrados (um por linha)
    └── partida/      # Um arquivo de histórico por jogador
```

### Funções principais (`jogovelha.c`)

| Função | O que faz |
|---|---|
| `EscolhaMenu` | Exibe o menu principal e valida a opção escolhida |
| `ImprimeUsuarios` | Lista os usuários cadastrados com paginação |
| `ImprimeLayout` | Desenha o tabuleiro colorido durante a partida |
| `CondicaoVitoria` | Verifica as 8 combinações vencedoras (3 linhas, 3 colunas, 2 diagonais) |
| `resultado` | Redesenha o tabuleiro destacando a linha vencedora |
| `imprimePlacar` | Exibe o placar da partida em uma moldura |
| `ImprimeInicial` | Mostra o título do jogo |
| `limpaBuffer` | Limpa o buffer de entrada após leituras com `getchar` |

## 💾 Armazenamento de dados

| Arquivo | Formato | Conteúdo |
|---|---|---|
| `dados/usuarios.txt` | Texto | Nomes dos jogadores, um por linha |
| `dados/partida/<jogador>.txt` | **Binário** | Registros `struct Historco` com vencedor, perdedor, quem jogou de `X`/`O` e o placar |

> O histórico usa a extensão `.txt`, mas é gravado em formato binário (`fwrite`/`fread`), então não deve ser aberto em um editor de texto.

## 🧠 Conceitos de C aplicados

| Conceito | Onde aparece |
|---|---|
| **Modularização** | Separação em `main.c`, `jogovelha.c` e `jogovelha.h` |
| **Vetores** | Tabuleiro como vetor de 9 posições; vetores de strings para os jogadores |
| **Strings** | `strcmp`, `strcpy`, `strlen`, `strcspn`, `snprintf`, `stricmp` |
| **`struct` e `typedef`** | Registro `Historco` para o histórico de partidas |
| **Ponteiros** | Passagem por referência (`EscolhaMenu(&menu)`, `CondicaoVitoria(..., &vitoria)`) |
| **Arquivos de texto** | `fopen`, `fscanf`, `fprintf` para os usuários |
| **Arquivos binários** | `fwrite`, `fread`, `fseek` para o histórico |
| **Estruturas de repetição e decisão** | `do while`, `for`, `switch`, `if` aninhados |
| **Números aleatórios** | `rand` e `srand(time(NULL))` para o dado |
| **Localização** | `setlocale` para acentuação em português |
| **Escape ANSI** | Cores e posicionamento do cursor (`\033[91m`, `\033[s`, `\033[u`) |
| **Validação de entrada** | Tratamento de opções inválidas e limpeza de buffer |

## 🛠️ Tecnologias e ferramentas

- **Linguagem:** C
- **IDE:** Dev-C++ (compilador GCC/MinGW)
- **Bibliotecas:** `stdio.h`, `stdlib.h`, `string.h`, `math.h`, `time.h`, `locale.h`
- **Sistema:** Windows

## ▶️ Como executar

### Pelo Dev-C++ (recomendado)

Como o programa tem mais de um arquivo `.c`, é preciso criar um **projeto** para linkar tudo corretamente:

1. Clone o repositório:
   ```bash
   git clone https://github.com/LuizPhernandoDev/jogo_da_velha.git
   ```
2. No Dev-C++, vá em **Arquivo → Novo → Projeto → Console Application (C)**.
3. Adicione `main.c`, `jogovelha.c` e `jogovelha.h` ao projeto.
4. Compile e execute com **F11**.

### Pelo terminal (GCC / MinGW)

```bash
gcc main.c jogovelha.c -o jogovelha
jogovelha.exe
```

> 💡 Execute o jogo sempre a partir da mesma pasta, pois a pasta `dados/` é criada no diretório atual.

## ⚠️ Observações importantes

- **Somente Windows:** o jogo usa comandos do sistema como `cls` e `pause`, além de `stricmp`, que não existem no Linux/macOS.
- **Terminal recomendado:** Windows 10 ou superior, para exibir corretamente as cores ANSI.
- **Codificação dos arquivos:** os desenhos do tabuleiro usam caracteres do console do Windows. Se editar o código em outro editor, mantenha a codificação padrão do Dev-C++ (ANSI); salvar em UTF-8 faz as molduras aparecerem quebradas.
- Os nomes dos jogadores têm no máximo **9 caracteres** e não podem conter espaços.

## 🚀 Próximas melhorias

- [x] Persistência de dados (usuários e histórico de partidas)
- [x] Placar e partidas em melhor de 3, 5 ou 7
- [ ] Modo contra o computador (IA simples, evoluindo para Minimax)
- [ ] Ranking geral com vitórias e derrotas por jogador
- [ ] Compatibilidade com Linux/macOS (substituir `system("cls")` e `system("pause")`)
- [ ] Refatorar as telas repetidas em funções reutilizáveis

## 👤 Autor

**Luiz Phernando**
GitHub: [@LuizPhernandoDev](https://github.com/LuizPhernandoDev)

---
⭐ Se gostou do projeto, deixe uma estrela!