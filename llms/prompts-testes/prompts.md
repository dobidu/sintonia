# Prompts de Geração de Testes

---

## Prompt 1 — Testes Catch2 para uma classe

```
Gere testes Catch2 v3 para a classe abaixo em C++17.

Cubra obrigatoriamente:
  - Construção com parâmetros válidos e inválidos (deve lançar exceção?)
  - Semântica de cópia: cópia produz objeto independente
  - Semântica de movimento: objeto de origem fica em estado vazio/válido
  - Todos os métodos públicos: comportamento normal e edge cases
  - Acesso fora dos limites (se aplicável): deve lançar std::out_of_range
  - Métodos que modificam estado: verificar o antes e o depois

Use Catch2 idiomático:
  - TEST_CASE com tags descritivos: [NomeDaClasse][categoria]
  - SECTION para variantes dentro de um TEST_CASE
  - Catch::Approx para comparações de float
  - REQUIRE_THROWS_AS para exceções com tipo específico
  - REQUIRE_NOTHROW para operações que nunca devem lançar

Classe a testar:
[COLE A DECLARAÇÃO .hpp AQUI]
```

---

## Prompt 2 — TDD: testes antes da implementação

```
Vou implementar a função/classe abaixo. Antes de implementar, gere os testes
Catch2 que ela deve passar (TDD — Test Driven Development).

Os testes devem:
  - Falhar se a implementação estiver errada
  - Passar se a implementação estiver correta
  - Cobrir casos normais, limites e erros esperados

Especificação:
[DESCREVA A INTERFACE/COMPORTAMENTO EM PORTUGUÊS]
```

---

## Prompt 3 — Detectar casos que o LLM esqueceu

```
Revise os testes Catch2 abaixo e identifique:
  1. Casos não cobertos (edge cases, erros, estados inválidos)
  2. Testes que testam a implementação em vez do comportamento
     (testes frágeis que quebram com refatoração interna)
  3. Uso incorreto de Catch2 (REQUIRE vs CHECK, Approx ausente para float)

Testes existentes:
[COLE OS TESTES AQUI]

Classe testada:
[COLE O HEADER AQUI]
```

---

## Checklist de qualidade dos testes gerados

- [ ] Usa `Catch::Approx` para toda comparação de `float`/`double`
- [ ] Testa `REQUIRE_THROWS_AS` com o tipo correto de exceção
- [ ] Verifica que cópia produz objeto **independente** (modifica cópia, verifica original)
- [ ] Verifica que movimento esvazia o objeto de origem (`size() == 0` ou similar)
- [ ] Não testa detalhes internos (nomes de variáveis privadas, ordem de inicialização)
- [ ] Cada TEST_CASE tem descrição legível e tags úteis para filtro (`ctest -R`)
