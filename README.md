# Backtracking em C

Demonstração didática de **backtracking** em C, usando o problema clássico da
**Soma de Subconjuntos** (*Subset Sum*): dado um conjunto de números positivos e
um valor alvo, encontrar **todas** as combinações cuja soma seja exatamente o alvo.

O programa tem um **modo detalhado (`-v`)** que imprime a árvore de decisões,
mostrando passo a passo cada escolha, cada poda e cada volta do algoritmo.

![Execução padrão](docs/img/execucao-padrao.png)

---

## O que é backtracking?

Backtracking ("voltar atrás") é uma técnica para resolver problemas em que a
solução é construída **uma escolha de cada vez**. A ideia é:

1. **Escolher**: tome uma decisão (ex.: colocar um número na combinação).
2. **Explorar**: continue resolvendo o resto do problema a partir dessa escolha (recursão).
3. **Desfazer**: ao voltar da recursão, desfaça a escolha e tente a próxima alternativa.

Se em algum momento fica claro que o caminho atual **não pode** levar a uma
solução, o algoritmo desiste dele imediatamente — isso se chama **poda**. É a poda
que torna o backtracking melhor do que testar todas as possibilidades às cegas.

É a mesma técnica usada em labirintos, Sudoku, problema das N-rainhas,
permutações, coloração de grafos etc.

### Aplicando ao problema

Para cada número só existem duas escolhas: **incluir** ou **pular**. Isso forma
uma árvore binária de decisões. Com `{2, 4, 6, 8}` e alvo `10`:

```
                          soma 0
              inclui 2 /          \ pula 2
                 soma 2              soma 0
        inclui 4 /    \ pula 4    inclui 4 /   \ pula 4
           soma 6     soma 2        soma 4      soma 0
     inclui 6 /        ...    inclui 6 /          ...
        soma 12 ✗                soma 10 ✓  -> {4, 6}
        (poda)
```

- ✓ quando a soma chega exatamente ao alvo → **solução encontrada**.
- ✗ quando a soma passa do alvo → **poda**: como todos os números são positivos,
  somar mais só piora, então não adianta continuar por esse galho.

---

## Como compilar e executar

Precisa apenas de um compilador C (GCC, MinGW no Windows, Clang…).

**Com Make:**

```bash
make            # compila
make run        # roda o exemplo padrão
make demo       # roda o exemplo mostrando a árvore de decisões
```

**Direto com o GCC (Windows ou Linux):**

```bash
gcc -Wall -Wextra -std=c99 -O2 -o backtracking src/backtracking.c
./backtracking          # no Windows: backtracking.exe
```

### Opções

```
backtracking [-v] [alvo n1 n2 ... nN]

  -v, --verbose   mostra a árvore de decisões do backtracking
  -h, --help      mostra a ajuda
```

| Comando | O que faz |
|---|---|
| `./backtracking` | exemplo padrão: números `{2, 4, 6, 8}`, alvo `10` |
| `./backtracking -v` | o mesmo exemplo, mostrando cada passo |
| `./backtracking 15 3 5 7 10 2` | alvo `15` com os números `3, 5, 7, 10, 2` |

---

## Prints da execução

### Modo detalhado (`-v`)

Cada nível de `|` é um nível da recursão. Leia de cima para baixo:

- `+ inclui` (azul) — o número entra na combinação
- `- pula` (laranja) — o número fica de fora
- `[X] poda` (vermelho) — a soma passou do alvo, o algoritmo **volta**
- `[-] sem mais números` (cinza) — chegou ao fim da lista sem atingir o alvo, **volta**
- `[OK] Solucao` (verde) — encontrou uma combinação válida

![Execução em modo detalhado](docs/img/execucao-verbose.png)

### Entrada personalizada

![Execução com entrada personalizada](docs/img/execucao-personalizada.png)

---

## Como o código funciona

Todo o programa está em [`src/backtracking.c`](src/backtracking.c). O coração é
a função recursiva `backtrack`:

```c
static void backtrack(Contexto *c, int indice, int soma) {
    if (soma == c->alvo) {           /* 1) achou: imprime a solução */
        imprimir_solucao();
        return;
    }
    if (soma > c->alvo) return;      /* 2) poda: passou do alvo     */
    if (indice == c->tamanho) return;/* 3) acabaram os números      */

    int x = c->numeros[indice];

    c->escolhido[indice] = 1;            /* ESCOLHE: inclui x           */
    backtrack(c, indice + 1, soma + x);  /* EXPLORA                     */
    c->escolhido[indice] = 0;            /* DESFAZ a escolha            */

    backtrack(c, indice + 1, soma);      /* tenta a outra opção: pula x */
}
```

*(versão simplificada; o arquivo real também conta estatísticas e imprime a árvore no modo `-v`)*

- **`indice`** — qual número está sendo decidido agora.
- **`soma`** — soma dos números escolhidos até aqui. É passada por valor, então
  ao voltar da recursão ela "volta sozinha" ao valor anterior.
- **`escolhido[]`** — marca quais números estão na combinação atual. Esse vetor
  é compartilhado entre as chamadas, por isso precisa ser **desfeito
  manualmente** (`escolhido[indice] = 0`) — esse é o passo que dá nome ao
  *backtracking*.
- A struct **`Contexto`** agrupa os dados fixos (números, alvo) e as
  estatísticas (chamadas recursivas, podas, soluções), evitando funções com
  muitos parâmetros e variáveis globais.

A função `main` lê os argumentos (`-v`, alvo e números), valida que são inteiros
positivos, zera o contexto e chama `backtrack(&c, 0, 0)` — começando no primeiro
número com soma zero.

### Complexidade

No pior caso a árvore tem `2^n` folhas (cada número entra ou não), ou seja,
**O(2ⁿ)**. A poda não muda o pior caso, mas na prática corta muitos galhos:
no exemplo, em vez de visitar os 31 nós da árvore completa, o programa faz
27 chamadas e abandona 5 caminhos cedo. Com listas maiores e alvos pequenos, a
diferença é bem maior.

### Limitações

- Só aceita números **positivos** — a poda `soma > alvo` depende disso.
- Números repetidos geram soluções "repetidas" (ex.: `{5, 5}` com alvo `5`
  encontra `{5}` duas vezes, uma para cada posição).
- Máximo de 32 números (`MAX_NUMEROS`); acima disso o tempo `2ⁿ` já fica impraticável.

---

## Estrutura do projeto

```
Backtracking-in-C/
├── src/
│   └── backtracking.c   # código-fonte comentado
├── docs/img/            # prints da execução usados neste README
├── Makefile
├── LICENSE
└── README.md
```

## Licença

Distribuído sob a licença MIT. Veja [LICENSE](LICENSE).
