# Lista de Exercícios — Aula 11

## Como compilar (g++ / MinGW)

```
ex1:  g++ ex1/main.cpp -o ex1
ex2:  g++ ex2/main.cpp ex2/outro.cpp -o ex2
ex3:  g++ ex3/main.cpp -o ex3
ex4:  g++ ex4/main.cpp -o ex4
ex5:  g++ ex5/main.cpp -o ex5
ex6:  g++ ex6/main.cpp ex6/Aluno.cpp -o ex6
ex7:  g++ ex7/main.cpp ex7/Jogo.cpp ex7/Pergunta.cpp -o ex7
```

---

## 1. Namespaces

Os namespaces `Cadastro` e `Relatorios` têm uma função com o mesmo nome, `exibir()`. Isso não dá conflito porque cada uma fica dentro do seu próprio escopo. Para chamar, usa-se o operador de resolução de escopo `::`, como em `Cadastro::exibir()` e `Relatorios::exibir()`.

**Diferença entre `using` e `using namespace`:**

- `using Cadastro::exibir;` é uma *declaração using*. Ela traz para o escopo atual **só aquele nome**. Os outros nomes do namespace continuam precisando do `::`.
- `using namespace Relatorios;` é uma *diretiva using*. Ela torna visíveis **todos** os nomes do namespace de uma vez.

A declaração é mais segura porque deixa claro o que está sendo usado. A diretiva é mais prática, mas pode gerar ambiguidade: se as duas diretivas, `using namespace Cadastro;` e `using namespace Relatorios;`, estivessem no mesmo escopo, chamar `exibir()` daria erro de compilação, porque o compilador não saberia qual das duas usar. Por isso não se recomenda `using namespace` em arquivos de cabeçalho.

## 2. Namespace anônimo

A função `registrar()` e a variável `contador` estão dentro de um `namespace { ... }` sem nome. Tudo o que é declarado num namespace anônimo tem **ligação interna** (internal linkage): só existe e só pode ser acessado **dentro do arquivo `.cpp` em que foi declarado**.

Para demonstrar, `main.cpp` e `outro.cpp` têm cada um uma função `registrar()` e uma variável `contador`, com o mesmo nome. O programa compila e linka sem erro de "múltipla definição", e cada arquivo usa a sua própria versão (contadores independentes: 1, 2, 3 em um e 101 no outro). Se essas funções fossem globais comuns, o linker acusaria conflito.

É o equivalente moderno de declarar a função como `static` no escopo do arquivo.

## 3. Funções e classes amigas

A classe `Produto` tem `nome`, `preco` e `quantidade` como atributos privados. A função externa `exibirProduto()` não é membro da classe, mas foi declarada como `friend` dentro dela, então consegue acessar diretamente os atributos privados.

**Por que o uso excessivo de amizade enfraquece o encapsulamento:**
o encapsulamento serve para que só a própria classe mexa nos seus dados internos, e o resto do código use apenas a interface pública. Cada `friend` abre uma exceção a essa regra: código de fora passa a depender da implementação interna. Se houver muitas funções e classes amigas, qualquer mudança nos atributos privados obriga a alterar todas elas, fica difícil garantir que os dados continuem válidos e a classe perde o controle sobre o próprio estado. O ideal é usar `friend` só quando realmente necessário (por exemplo, para sobrecarregar `operator<<`) e preferir getters ou métodos públicos.

## 4. Tratamento de exceções

A função `dividir()` verifica se o divisor é zero. Se for, ela usa `throw` para lançar um `std::runtime_error`. Quem chama coloca a chamada num bloco `try`, e o `catch` captura a exceção e mostra a mensagem com `e.what()`. Assim o programa não trava e continua executando normalmente depois do erro (os testes fixos mostram uma divisão por zero no meio de divisões válidas).

## 5. Exceções personalizadas e stack unwinding

`SaldoInsuficienteException` herda de `std::exception` e sobrescreve `what()` para devolver uma mensagem própria.

**Ordem de execução (saída do programa):**

```
Construtor: objeto local do bloco try
Construtor: objeto local de processar()
Construtor: objeto local de sacar()
Destrutor: objeto local de sacar()
Destrutor: objeto local de processar()
Destrutor: objeto local do bloco try
Excecao capturada no main: ...
```

1. O `main` entra no `try` e cria `r1`, depois chama `processar()`, que cria `r2` e chama `sacar()`, que cria `r3`.
2. Em `sacar()` o valor é maior que o saldo, e uma exceção é lançada com `throw`.
3. Começa o **desenrolamento da pilha (stack unwinding)**: o programa sai de cada função sem executar o resto dela (a linha "Esta linha nao executa..." nunca aparece) e, ao sair de cada escopo, chama o destrutor dos objetos locais. Isso acontece na **ordem inversa da criação**: `r3`, depois `r2`, depois `r1`.
4. Só depois de destruir tudo até o `try` é que o `catch` do `main` é executado.

Isso garante que os recursos (memória, arquivos etc.) sejam liberados mesmo quando há erro, que é a ideia do RAII.

**Função `noexcept`:** `calcularTaxa()` foi marcada como `noexcept`, o que indica ao compilador e a quem lê o código que ela **não lança exceções**. Isso serve como documentação e permite ao compilador otimizar (não precisa gerar código de desenrolamento para ela). Se uma função `noexcept` lançar uma exceção mesmo assim, o programa chama `std::terminate()` e encerra. O `what()` da exceção personalizada também é `noexcept`, como exige `std::exception`.

## 6. Organização modular

- `Aluno.hpp`: declaração da classe (atributos e protótipos dos métodos).
- `Aluno.cpp`: implementação dos métodos (`Aluno::media()`, `Aluno::exibir()` etc.).
- `main.cpp`: usa a classe.

O cabeçalho é protegido com **include guards**:

```cpp
#ifndef ALUNO_HPP
#define ALUNO_HPP
...
#endif
```

Na primeira inclusão, `ALUNO_HPP` não está definido, então o conteúdo entra e a macro é definida. Nas inclusões seguintes no mesmo arquivo, o `#ifndef` é falso e o conteúdo é pulado. Para demonstrar, o `main.cpp` inclui `Aluno.hpp` duas vezes e compila sem erro de "redefinição da classe". O `#pragma once` faz a mesma coisa de forma mais curta (é usado no exercício 7).

## 7. Desafio integrador: "I want to play a game"

Jogo de perguntas e respostas no terminal, com 5 perguntas de múltipla escolha sobre o conteúdo da aula.

**Arquivos:**

- `Excecoes.hpp`: exceções personalizadas `EntradaInvalidaException` (o usuário digitou algo que não é número) e `OpcaoForaDoIntervaloException` (número fora das alternativas), ambas derivadas de `std::exception`.
- `Pergunta.hpp` / `Pergunta.cpp`: classe `Pergunta` (enunciado, alternativas, resposta correta).
- `Jogo.hpp` / `Jogo.cpp`: classe `Jogo` (lista de perguntas, pontuação, leitura e validação das respostas).
- `main.cpp`: cadastra as perguntas e inicia o jogo.

**Boas práticas da aula demonstradas em funcionamento:**

1. **Namespaces**: todo o código do jogo fica no namespace `Quiz` (`Quiz::Jogo`, `Quiz::Pergunta`).
2. **Namespace anônimo**: `converterParaInteiro()` e `MAX_TENTATIVAS` ficam num namespace anônimo dentro de `Jogo.cpp`, visíveis só nesse arquivo.
3. **Tratamento de exceções com exceção personalizada**: se o jogador digita letras ("abc", "2x") ou um número fora das opções, uma exceção é lançada e tratada, o erro é mostrado e o jogo pede a resposta de novo (até 3 tentativas), sem travar.
4. **Organização modular**: cada classe tem seu `.hpp` e `.cpp`, e os cabeçalhos usam `#pragma once`.
5. **`noexcept`**: em `what()`, `totalAlternativas()` e `getPontos()`.
