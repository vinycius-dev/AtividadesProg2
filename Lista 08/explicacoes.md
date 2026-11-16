# Lista de Exercícios da Aula 8 — Explicações

Compilar qualquer exercício com:

```
g++ -std=c++17 ex01_matriz_dinamica.cpp -o ex01
./ex01
```

---

## 1. MatrizDinamica

A matriz é um vetor de ponteiros (`int**`), e cada linha é alocada separadamente com `new int[colunas]`. Por isso o destrutor libera primeiro cada linha e depois o vetor de ponteiros.

O construtor de cópia não copia o ponteiro `dados`: ele aloca uma matriz nova do mesmo tamanho e copia valor por valor. Assim, a cópia tem sua própria memória e alterar `copia` não afeta `original`, como mostra a saída do programa (a diagonal da cópia vira 100, 200, 300 e a original continua 1, 5, 9).

## 2. Construtores sobrecarregados

A classe `Retangulo` tem três construtores que se diferenciam pela quantidade de parâmetros:

- `Retangulo()` → 1 × 1
- `Retangulo(double l, double a)` → largura e altura informadas
- `Retangulo(double lado)` → quadrado, com largura = altura = lado

O compilador escolhe qual chamar de acordo com os argumentos usados na criação do objeto.

## 3. Lista de inicialização de membros

O atributo `codigo` foi declarado como `const int`. Um atributo constante precisa receber seu valor no momento em que é criado e não pode ser alterado depois.

Quando o construtor entra no corpo `{ }`, todos os atributos já foram construídos. Então, fazer `codigo = c;` dentro do corpo seria uma **atribuição** a uma constante já existente, e o compilador dá erro. A lista de inicialização (`: codigo(c), nome(n), preco(p)`) roda **antes** do corpo e inicializa o atributo diretamente, que é a única forma válida para `const` (e também para referências).

Para os outros atributos, a lista também é melhor: no caso da `string`, atribuir no corpo faria o objeto ser construído vazio e depois receber outro valor (duas operações); com a lista ele já nasce com o valor certo.

## 4. Cópia rasa e cópia profunda

Se a classe só tem um `int* valor` e não define construtor de cópia, o compilador gera um que copia membro a membro. Ou seja, copia o **endereço** guardado no ponteiro, e não o inteiro apontado.

No programa, `NumeroRaso b = a;` faz `a.valor` e `b.valor` apontarem para o mesmo endereço (os dois endereços impressos são iguais). Problemas:

- **Alteração:** mudar `*b.valor` para 50 também muda o valor visto por `a`, já que é a mesma memória.
- **Destruição:** se a classe tivesse um destrutor com `delete valor`, ao sair do escopo os dois objetos tentariam liberar o mesmo endereço (*double free*), o que causa comportamento indefinido e normalmente derruba o programa.
- **Ponteiro pendente:** se um objeto for destruído antes, o outro continua com um ponteiro para memória já liberada; qualquer acesso depois disso é inválido.

Na cópia profunda (`NumeroProfundo`), o construtor de cópia faz `valor = new int(*outro.valor);`, ou seja, aloca um inteiro novo e copia apenas o conteúdo. Cada objeto passa a ter sua memória, os endereços impressos são diferentes, alterar `d` não afeta `c` e cada destrutor libera só o que é seu.

## 5. ArquivoTexto e RAII

O construtor abre o `ofstream` e verifica `is_open()`, avisando se a abertura falhar (o teste com `/pasta_inexistente/teste.txt` mostra isso). O destrutor fecha o arquivo.

O objeto `log` foi criado dentro de um bloco `{ }`. Quando a execução sai do bloco, o destrutor é chamado automaticamente e a mensagem "fechado pelo destrutor" aparece antes de "Depois do bloco".

Isso é **RAII** (*Resource Acquisition Is Initialization*): o recurso (o arquivo) é adquirido no construtor e liberado no destrutor, então a vida do recurso fica presa à vida do objeto. Não precisa lembrar de chamar `close()`, e o arquivo é fechado mesmo se a função terminar mais cedo por um `return` ou por uma exceção.

## 6. Ordem de construção e destruição

Saída obtida:

```
Criando Objeto global
Inicio do main
Criando Objeto 1 (main)
Criando Objeto 2 (bloco)
Dentro do bloco
Destruindo Objeto 2 (bloco)
Criando Objeto da funcao
Executando funcao
Destruindo Objeto da funcao
Criando Objeto 3 (main)
Fim do main
Destruindo Objeto 3 (main)
Destruindo Objeto 1 (main)
Destruindo Objeto global
```

Objetos locais ficam na pilha (*stack*) e só existem dentro do escopo onde foram declarados. Quando a execução chega ao `}` que fecha o escopo, o compilador chama o destrutor de cada objeto local daquele escopo.

- O objeto 2 morre logo ao sair do bloco, antes do objeto 3 sequer ser criado.
- O objeto da função morre quando `funcao()` retorna.
- No fim do `main`, os objetos são destruídos na **ordem inversa** da criação (3 antes de 1), porque o último a ser empilhado é o primeiro a sair.
- O objeto global é criado antes do `main` e destruído depois que ele termina.

## 7. Sobrecarga de funções

O compilador diferencia funções sobrecarregadas pela **assinatura**: nome + quantidade, tipo e ordem dos parâmetros.

Um detalhe: retângulo (largura, altura) e triângulo (base, altura) recebem os mesmos dois `double`. Se fossem escritas como `calcularArea(double, double)` as duas, teriam a mesma assinatura e o compilador acusaria redefinição. Por isso a versão do triângulo recebe um parâmetro a mais, do tipo `Forma`, que deixa a assinatura diferente:

- `calcularArea(double)` → quadrado
- `calcularArea(double, double)` → retângulo
- `calcularArea(Forma, double, double)` → triângulo

O tipo de retorno sozinho não serve para diferenciar porque, na chamada, o compilador decide qual função usar olhando apenas os argumentos. Em `calcularArea(5.0);`, se existissem `int calcularArea(double)` e `double calcularArea(double)`, não haveria como saber qual chamar (o valor de retorno pode inclusive ser ignorado). Por isso duas funções que só diferem no retorno são um erro de redeclaração.

## 8. Contador

- **Pré-fixado** `Contador& operator++()`: incrementa e devolve uma referência para o próprio objeto, já com o novo valor.
- **Pós-fixado** `Contador operator++(int)`: guarda uma cópia do estado atual, incrementa o objeto e devolve a **cópia antiga** por valor. O parâmetro `int` não é usado; ele só existe para o compilador distinguir as duas versões.

No teste, com o valor 5, `++c` retorna 6 e o contador fica 6. Em seguida `c++` retorna 6 (valor antes do incremento) e o contador passa a 7. O pré-fixado é mais eficiente, porque não precisa criar a cópia temporária.

O valor é `unsigned int`, então o contador nunca fica negativo.

## 9. Vetor3D

- `a + b` soma coordenada por coordenada: (1, 2, 3) + (4, 5, 6) = (5, 7, 9). Geometricamente, é o vetor resultante de colocar um vetor no fim do outro (regra do paralelogramo).
- `a * b` é o produto escalar: 1·4 + 2·5 + 3·6 = 32. O resultado é um número, não um vetor, e vale |a|·|b|·cos θ. Por isso o teste com (1, 0, 0) e (0, 1, 0) dá 0: os vetores são perpendiculares (cos 90° = 0). Escalar positivo indica ângulo agudo, e negativo indica ângulo obtuso.

Os operadores retornam um novo objeto (ou um `double`) e são `const`, então não modificam os operandos, igual ao `+` e `*` de números. Com a sobrecarga, a expressão `a + b` fica igual à notação matemática, mais legível do que `a.somar(b)`.

## 10. Regras da sobrecarga

**(a) Criar um operador novo — não permitido.** Só é possível sobrecarregar operadores que já existem na linguagem. Não dá para criar `**`, `<>` ou `@`. A gramática da linguagem é fixa.

**(b) Alterar a precedência de `+` — não permitido.** A sobrecarga muda só o que o operador faz, não como a expressão é lida. Precedência, associatividade e número de operandos continuam os mesmos. No programa, `2 + 3 * 4` continua dando 14.

**(c) Soma entre objetos de uma classe própria — permitido.** É o uso normal da sobrecarga, como `Dinheiro + Dinheiro` no código, e como no Vetor3D e no Buffer.

**(d) Redefinir a soma entre dois `int` — não permitido.** Pelo menos um operando de um operador sobrecarregado precisa ser de um tipo definido pelo usuário (classe ou enum). Os operadores entre tipos primitivos não podem ser alterados; se pudessem, um código podia mudar o comportamento de todo o resto do programa.

**(e) Usar `+` para excluir registros — compila, mas é má prática.** A linguagem não proíbe, e no código `cad + "Bruno"` remove o Bruno. O problema é o **princípio da menor surpresa**: um operador deve fazer o que qualquer pessoa espera dele. Quem lê `cad + "Bruno"` entende que o Bruno está sendo **adicionado**. Os riscos são:

- o código fica enganoso e difícil de manter;
- outro programador pode usar o operador achando que adiciona e apagar dados sem perceber;
- `+` costuma ser usado junto com `+=`, e combinações assim ficam incoerentes.

O correto é um método com nome claro, como `remover("Bruno")`, que deixa a intenção explícita.

## 11. StringSegura com `= default` e `= delete`

Declarações principais:

```cpp
StringSegura() = default;
StringSegura(const StringSegura& outra);
StringSegura& operator=(const StringSegura&) = delete;
StringSegura(StringSegura&& outra) noexcept;
StringSegura& operator=(StringSegura&& outra) noexcept;
```

- `= default` foi usado no construtor padrão. Como existe outro construtor (`StringSegura(const char*)`), o compilador não geraria o padrão sozinho; o `= default` pede explicitamente a versão gerada. Os atributos têm inicializador na declaração (`dados = nullptr`, `tamanho = 0`), então o objeto criado assim é uma string vazia segura, e o `delete[]` do destrutor em `nullptr` não faz nada.
- `= delete` foi usado na atribuição por cópia (`s2 = s4`). Qualquer tentativa de usar essa operação vira erro de compilação.
- O construtor e a atribuição por movimento transferem o ponteiro para o novo objeto e deixam o antigo com `nullptr`, sem alocar nem copiar caracteres. São `noexcept`, o que permite que containers como `vector` usem o movimento ao realocar.

Usos permitidos (estão no `main`):

```cpp
StringSegura s1("Ola, mundo");
StringSegura s2(s1);              // construtor de cópia
StringSegura s3(std::move(s1));   // construtor de movimento
s4 = std::move(s3);               // atribuição por movimento
```

Uso rejeitado:

```cpp
s2 = s4;
// error: use of deleted function 'StringSegura& StringSegura::operator=(const StringSegura&)'
```

## 12. Buffer

Cada operação especial tem um papel:

- **Construtor parametrizado:** aloca o vetor no heap e inicializa todos os elementos. É `explicit` para evitar que um número vire Buffer sem querer.
- **Destrutor:** libera o vetor com `delete[]`. Como é chamado automaticamente, não há vazamento mesmo quando uma exceção é lançada.
- **Construtor de cópia e atribuição por cópia:** fazem cópia profunda, então dois Buffers nunca compartilham o mesmo vetor (no teste, alterar `copia[0]` não muda `a`). A atribuição aloca o novo vetor antes de apagar o antigo, então se o `new` falhar o objeto continua válido, e o teste `this != &outro` evita problemas em `x = x`.
- **Construtor e atribuição por movimento:** pegam o ponteiro do objeto temporário em vez de copiar todos os elementos, e deixam o original com `nullptr` e tamanho 0. É uma operação O(1), enquanto a cópia é O(n). O objeto movido ainda pode ser destruído com segurança.
- **`operator+`:** cria um Buffer novo com a soma elemento a elemento. Se os tamanhos forem diferentes, lança `invalid_argument`, já que não existe soma elemento a elemento nesse caso. No teste, somar o Buffer de 4 com o de 3 cai no `catch`.
- **`operator[]`:** verifica o índice e lança `out_of_range` se for inválido.

Ao final da execução aparecem 5 mensagens de destrutor com memória sendo liberada, uma para cada Buffer que ainda tinha recurso (`soma` foi movido e ficou vazio, então seu destrutor não libera nada). Os programas foram compilados com AddressSanitizer e não apresentaram vazamento nem acesso inválido.
