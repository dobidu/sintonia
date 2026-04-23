# Prompts de Refatoração

---

## Prompt 1 — Análise SOLID

```
Analise o código C++17 abaixo e identifique violações dos cinco princípios SOLID.

Para cada violação encontrada:
  1. Nomeie o princípio violado (SRP / OCP / LSP / ISP / DIP)
  2. Cite a linha ou método problemático
  3. Explique por que é uma violação (o que fica difícil de fazer por causa dela)
  4. Mostre o código refatorado que a corrige

Convenções a manter: snake_case, C++17, sem new/delete crus.

Código:
[COLE O CÓDIGO AQUI]
```

---

## Prompt 2 — Extrair classe (SRP)

```
O método abaixo faz coisas demais e viola SRP. Extraia as responsabilidades
em classes separadas, mantendo a interface pública original funcionando.

Linguagem: C++17, snake_case, smart pointers.

Método original:
[COLE O MÉTODO AQUI]

Saída esperada:
  - Novas classes com responsabilidades únicas
  - Classe original refatorada que delega para as novas
  - Nenhuma mudança na interface pública observável externamente
```

---

## Prompt 3 — Aplicar DIP (injeção de dependência)

```
Este código depende diretamente de [CLASSE_CONCRETA], impossibilitando testes
sem [RECURSO_EXTERNO]. Refatore aplicando o Dependency Inversion Principle:

  1. Crie uma interface abstrata que [CLASSE_CONCRETA] implementa
  2. Modifique [CLASSE_CLIENTE] para depender da interface (via construtor)
  3. Mostre como criar um mock para testes sem [RECURSO_EXTERNO]

Código original:
[COLE AQUI]
```

---

## O que o LLM costuma errar nestes prompts

- **LSP**: confunde com "override correto" — não é a mesma coisa.
- **DIP**: aceita "uso de abstração" como suficiente, ignorando que a
  dependência ainda pode ser concreta via FetchContent ou include direto.
- **OCP**: sugere templates onde polimorfismo dinâmico seria mais adequado
  (e vice-versa) sem justificar o trade-off.
- **Regra dos cinco**: refatora a classe mas esquece as operações de movimento,
  tornando a classe mais lenta sem motivo.
