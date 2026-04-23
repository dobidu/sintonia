# LLMs como Copiloto no Ciclo OO

Material de suporte ao **Eixo 4** do plano de ensino:
uso crítico de assistentes baseados em LLM no desenvolvimento orientado a objetos.

## Estrutura

| Diretório | Conteúdo |
|---|---|
| `prompts-modelagem/` | Prompts para esboço de classes e diagramas UML |
| `prompts-refatoracao/` | Prompts para aplicar SOLID e padrões de projeto |
| `prompts-testes/` | Prompts para gerar testes Catch2 |
| `code-review-exercises/` | Código gerado por LLM com bugs para análise crítica |

## Regras de ouro

1. **Você é responsável** pelo código que entrega — "o LLM gerou" não é justificativa.
2. **Sempre compile e rode** o código gerado com `-fsanitize=address,undefined`.
3. **Sempre escreva pelo menos um teste** que valide o comportamento esperado.
4. **Verifique SOLID**: código gerado frequentemente viola SRP e DIP.
5. **Cheque a regra dos cinco**: LLMs tendem a esquecer `noexcept` no movimento.
