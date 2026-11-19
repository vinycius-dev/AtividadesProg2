# Lista de Exercícios da Aula 10 — Explicações

Compilar qualquer exercício com:

```
g++ -std=c++17 ex01_veiculo_carro.cpp -o ex01
./ex01
```

Os exercícios 4, 6 e 7 têm duas versões (`a`/`b` ou com sufixo `b`) para comparar o comportamento antes e depois da mudança pedida.

---

## 1. Herança: Veiculo e Carro

`Carro` herda publicamente de `Veiculo` (`class Carro : public Veiculo`). Com isso, todo `Carro` também tem o atributo `marca`, além do seu próprio `numeroPortas`. No `main`, o objeto `carro` acessa os dois atributos da mesma forma:

```
Marca: Volkswagen
Numero de portas: 4
```

## 2. Funções virtuais e sobrescrita

`emitirSom()` foi declarada `virtual` em `Veiculo` com uma mensagem genérica de motor. `Carro` e `Motocicleta` sobrescrevem o método com sua própria mensagem (buzina e ronco da moto).

O `override` faz o compilador verificar se o método realmente sobrescreve um método virtual da base. Se a assinatura estiver diferente (por exemplo, esquecer o `const`), em vez de criar um método novo sem perceber, o código não compila.

Também foi adicionado um destrutor virtual em `Veiculo`, já que a classe passa a ser usada de forma polimórfica (ver exercício 6).

## 3. Visibilidade na herança

Na classe `Funcionario`: `nome` é **public**, `salario` é **protected** e `documento` é **private**.

| Membro | Dentro de `Funcionario` | Dentro de `Gerente` (derivada) | No `main` |
|---|---|---|---|
| `nome` (public) | sim | sim | sim |
| `salario` (protected) | sim | sim | não |
| `documento` (private) | sim | não (só via `getDocumento()`) | não (só via `getDocumento()`) |

No programa, `Gerente::exibirDados()` e `aplicarAumento()` usam `nome` e `salario` diretamente. O `documento` só é obtido pelo método público `getDocumento()` da base.

Tentativas de acesso no `main` que o compilador rejeita:

```cpp
cout << g.salario;
cout << g.documento;
```

```
error: 'double Funcionario::salario' is protected within this context
error: 'std::string Funcionario::documento' is private within this context
```

Diferença entre os níveis:

- **public:** acessível por qualquer código.
- **protected:** acessível pela própria classe e pelas classes derivadas, mas não por código de fora.
- **private:** acessível apenas pela própria classe. Mesmo as derivadas não acessam diretamente (o membro existe dentro do objeto, mas não pode ser usado).

O **tipo de herança** limita a visibilidade máxima que os membros herdados terão na derivada:

| Membro na base | Herança `public` | Herança `protected` | Herança `private` |
|---|---|---|---|
| public | public | protected | private |
| protected | protected | protected | private |
| private | inacessível | inacessível | inacessível |

`Gerente` usa herança pública, então `nome` continua público. Já `GerenteProtegido` usa herança `protected`: dentro dela `nome` ainda pode ser usado (`mostrarNome()`), mas no `main` passa a ser inacessível:

```cpp
cout << gp.nome;
```

```
error: 'std::string Funcionario::nome' is inaccessible within this context
```

## 4. Polimorfismo dinâmico

Em `ex04_polimorfismo.cpp`, endereços de `Carro`, `Motocicleta` e `Veiculo` são guardados em um `vector<Veiculo*>`, e o laço chama `v->emitirSom()`. A função `tocar(const Veiculo&)` faz o mesmo com referências. Cada objeto executa sua própria versão:

```
Toyota: Bi-bi! Buzina do carro.
Yamaha: Ram-ram-ram! Ronco da moto.
Generico: Vrummm... ruido generico de motor.
```

Em `ex04b_sem_virtual.cpp` é o mesmo código, sem o `virtual` em `emitirSom()` (e, por consequência, sem o `override`, que só pode ser usado em funções virtuais). Agora todos executam a versão da base:

```
Toyota: Vrummm... ruido generico de motor.
Yamaha: Vrummm... ruido generico de motor.
Generico: Vrummm... ruido generico de motor.
```

- **Vinculação estática (early binding):** decidida em tempo de compilação, pelo **tipo do ponteiro ou da referência**. Como o ponteiro é `Veiculo*`, o compilador sempre chama `Veiculo::emitirSom()`, não importa o objeto apontado. É o que acontece sem `virtual`.
- **Vinculação dinâmica (late binding):** decidida em tempo de execução, pelo **tipo real do objeto**. Com `virtual`, cada objeto guarda um ponteiro para a sua tabela de funções virtuais (vtable), e a chamada busca nessa tabela a versão correta. Tem um pequeno custo de uma indireção a mais, mas é o que permite o polimorfismo.

## 5. Classe abstrata FormaGeometrica

`FormaGeometrica` tem `calcularArea()` e `calcularPerimetro()` como funções virtuais puras (`= 0`), ou seja, sem implementação na base. `Retangulo` e `Circulo` implementam as duas. O `main` guarda as figuras em um `vector<FormaGeometrica*>`, mostra área e perímetro de cada uma por polimorfismo e depois libera a memória com `delete`, usando o destrutor virtual.

Tentativa de instanciar a classe abstrata:

```cpp
FormaGeometrica f;
```

```
error: cannot declare variable 'f' to be of abstract type 'FormaGeometrica'
note:   because the following virtual functions are pure within 'FormaGeometrica':
```

Não é possível instanciar porque a classe está incompleta: ela declara que toda forma tem área e perímetro, mas não diz como calcular. Se o objeto existisse, uma chamada a `f.calcularArea()` não teria código para executar. A classe abstrata serve apenas como **contrato/interface** para as derivadas. Ainda assim, é possível ter ponteiros e referências para ela, que é exatamente o que permite tratar todas as figuras de forma uniforme. Uma derivada que não implemente todas as funções puras também continua abstrata.

## 6. Destrutor virtual

`RecursoArquivo` aloca um buffer de 1024 bytes no construtor e o libera no destrutor. O objeto é criado com `new` e destruído por um ponteiro `Recurso*`. Com o destrutor virtual (`ex06_destrutor_virtual.cpp`):

```
Recurso: construtor
RecursoArquivo: buffer de 1024 bytes alocado para dados.txt
Usando o recurso...
RecursoArquivo: buffer de dados.txt liberado
Recurso: destrutor
```

Os dois destrutores são chamados, na ordem inversa da construção (derivada primeiro, base depois).

Em `ex06b_sem_destrutor_virtual.cpp` o `virtual` foi removido:

```
Recurso: construtor
RecursoArquivo: buffer de 1024 bytes alocado para dados.txt
Usando o recurso...
Recurso: destrutor
```

Como o destrutor não é virtual, o `delete r` usa vinculação estática: olha só o tipo do ponteiro (`Recurso*`) e chama apenas `~Recurso()`. O destrutor de `RecursoArquivo` nunca roda, então:

- o buffer de 1024 bytes **não é liberado** (vazamento de memória);
- o mesmo vale para qualquer outro recurso da derivada (arquivo aberto, conexão, `string` interna `nomeArquivo`);
- pelo padrão C++, isso é **comportamento indefinido**. Compilando com AddressSanitizer, o programa é abortado com o erro `new-delete-type-mismatch`.

Em um programa que cria e destrói muitos objetos assim, a memória e os recursos vão se acumulando até esgotar. Regra prática: toda classe que será usada como base polimórfica deve ter destrutor virtual.

## 7. Herança múltipla e problema do diamante

```
        Dispositivo
         /       \
   Impressora   Scanner
         \       /
       Multifuncional
```

**Sem herança virtual (`ex07a_diamante.cpp`):** `Impressora` e `Scanner` herdam cada um sua própria cópia de `Dispositivo`, então o `Multifuncional` acaba com **duas** cópias. A saída mostra "Construindo Dispositivo" duas vezes, os dois subobjetos têm endereços diferentes, e alterar o id pelo caminho do Scanner não altera o da Impressora (100 e 200).

Acessar o membro diretamente não compila, porque o compilador não sabe qual das duas cópias usar:

```cpp
m.exibirId();
```

```
error: request for member 'exibirId' is ambiguous
```

No `ex07a` foi preciso qualificar o caminho (`m.Impressora::exibirId()` e `m.Scanner::exibirId()`).

**Com herança virtual (`ex07b_heranca_virtual.cpp`):** `Impressora` e `Scanner` herdam com `virtual public Dispositivo`. Assim existe um **único** subobjeto `Dispositivo` compartilhado: ele é construído uma vez só, `m.exibirId()` funciona sem ambiguidade, os dois caminhos apontam para o mesmo endereço e a alteração do id aparece pelos dois.

Com herança virtual, quem constrói a base compartilhada é a classe **mais derivada**. Por isso o construtor de `Multifuncional` chama `Dispositivo(id)` diretamente na lista de inicialização.

O **problema do diamante** é essa situação em que uma classe herda da mesma base por dois caminhos. Ela gera duplicação de dados (dois identificadores que podem ficar diferentes, o que não faz sentido para um único aparelho), ambiguidade no acesso aos membros e desperdício de memória. A herança virtual resolve fazendo os caminhos compartilharem uma só instância da base.

## 8. Sistema de notificações

`Notificacao` é abstrata, com `enviar()` virtual pura e destrutor virtual. `Email`, `SMS` e `NotificacaoPush` implementam `enviar()` cada uma do seu jeito (o e-mail tem assunto, o SMS corta mensagens longas e o push mostra o aplicativo). A `CentralNotificacoes` guarda tudo em um `vector<unique_ptr<Notificacao>>` e envia percorrendo a coleção, só com `n->enviar()`, sem `if` nem `switch` sobre o tipo. O `unique_ptr` libera cada notificação automaticamente no fim do programa, e as mensagens de "descartada" mostram o destrutor virtual sendo chamado.

- **Herança:** as três classes concretas herdam de `Notificacao` o destinatário, a mensagem e o construtor comum, sem repetir esse código.
- **Abstração:** `Notificacao` define *o que* toda notificação faz (pode ser enviada) sem dizer *como*. Não existe uma notificação "genérica"; a classe não pode ser instanciada.
- **Polimorfismo dinâmico:** a central só conhece `Notificacao*`. Em tempo de execução, cada chamada `enviar()` executa a implementação do tipo real do objeto, graças à vinculação dinâmica.
- **Princípio Aberto/Fechado:** o sistema está **aberto para extensão e fechado para modificação**. Para adicionar uma notificação por WhatsApp, basta criar `class WhatsApp : public Notificacao` com seu próprio `enviar() override`. A `CentralNotificacoes` e as classes existentes não precisam ser alteradas. Se a central usasse `if (tipo == "email") ... else if (tipo == "sms") ...`, cada novo tipo exigiria mexer nesse código, aumentando o risco de quebrar o que já funcionava.
