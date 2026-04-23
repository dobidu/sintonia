# Prompts de Modelagem OO

Copie, adapte e use com qualquer LLM. Avalie criticamente a resposta antes de usar.

---

## Prompt 1 — Esboço de classes a partir de domínio

```
Contexto:
  Projeto: Sintonia (mini-DAW em C++)
  Padrão: C++17, snake_case, identificadores em inglês, comentários em português
  Sem new/delete crus — use smart pointers e std::vector

Tarefa:
  Dado o domínio abaixo, identifique as classes principais, seus atributos
  (com tipos C++17 adequados) e métodos. Aplique SRP: cada classe tem uma
  única responsabilidade. Indique os relacionamentos (composição vs. herança).

Domínio:
  [DESCREVA SEU DOMÍNIO AQUI]

Saída esperada:
  1. Diagrama de classes em Mermaid (sintaxe classDiagram)
  2. Declarações C++ (.hpp) das classes com comentários em português
  3. Justificativa de cada decisão de herança vs. composição
```

---

## Prompt 2 — Hierarquia polimórfica

```
Preciso de uma hierarquia polimórfica em C++17 para o projeto Sintonia.

Classe base: [NOME_BASE]
  - Deve ser abstrata (não instanciável)
  - Destrutor virtual obrigatório
  - Método virtual puro: [ASSINATURA]
  - Membros concretos compartilhados: [LISTAR]

Classes derivadas: [LISTAR NOMES E DIFERENÇAS]

Convenções obrigatórias:
  - snake_case em tudo
  - Membros privados com sufixo _
  - override em todo virtual sobrescrito
  - Sem new/delete: use std::make_unique
  - Método clone() que retorna unique_ptr<[BASE]>

Gere: arquivo .hpp com declarações e arquivo .cpp com implementações.
Adicione comentários em português explicando cada decisão.
```

---

## Prompt 3 — UML de sequência para caso de uso

```
Gere um diagrama de sequência em Mermaid (sequenceDiagram) para o seguinte
caso de uso do Sintonia:

Caso de uso: [DESCREVA O FLUXO]
Participantes envolvidos: [LISTAR CLASSES]

Mostre: criação de objetos, chamadas de métodos, retornos e destruição.
Use sintaxe Mermaid válida. Após o diagrama, explique cada seta em português.
```

---

## O que avaliar na resposta

| Critério | O que verificar |
|---|---|
| Destrutor virtual | Existe em toda classe base polimórfica? |
| Regra dos cinco | Se há destrutor declarado, há também cópia e movimento? |
| const-correctness | Getters são `const`? Parâmetros read-only são `const&`? |
| Smart pointers | Usa `unique_ptr`/`shared_ptr` em vez de raw pointers? |
| SRP | Cada classe tem uma única responsabilidade? |
| Identificadores | Todos em inglês? Membros com sufixo `_`? |
