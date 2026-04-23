# Exercícios de Análise Crítica de Código Gerado por LLM

Cada arquivo nesta pasta é código **gerado por LLM com problemas reais**.
Seu trabalho: identificar os problemas, classificá-los e corrigi-los.

## Como usar

1. Leia o código **sem ver o gabarito** (arquivo `_gabarito.md`).
2. Liste todos os problemas que encontrar.
3. Compile com `-fsanitize=address,undefined` e interprete os erros.
4. Corrija e verifique que compila limpo sem warnings.
5. Compare com o gabarito.

## Exercícios

| Arquivo | Problemas principais | Dificuldade |
|---|---|---|
| `ex01_audio_buffer.cpp` | Regra dos cinco, raw pointer, sem validação | ⭐⭐ |
| `ex02_effect_chain.cpp` | Polimorfismo sem virtual dtor, slicing, OCP | ⭐⭐⭐ |
| `ex03_singleton.cpp` | Thread-safety, não-copiável, DIP | ⭐⭐ |
