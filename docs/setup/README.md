# Configuração do Ambiente de Desenvolvimento

## Requisitos mínimos

| Ferramenta | Versão mínima | Finalidade |
|---|---|---|
| GCC ou Clang | GCC ≥ 12 / Clang ≥ 15 | Compilador C++17 |
| CMake | ≥ 3.20 | Sistema de build |
| Git | ≥ 2.30 | Controle de versão |
| Catch2 | v3.x | Baixado automaticamente via FetchContent |
| nlohmann/json | v3.11 | Baixado automaticamente via FetchContent |
| Qt6 | ≥ 6.4 | Opcional — apenas para v2.4 |

---

## Ubuntu 22.04 / 24.04

```bash
# Atualizar índice de pacotes
sudo apt update

# Compilador e ferramentas essenciais
sudo apt install -y build-essential g++-12 clang-15 cmake git ninja-build

# Definir GCC 12 como padrão (se necessário)
sudo update-alternatives --install /usr/bin/g++ g++ /usr/bin/g++-12 100
sudo update-alternatives --install /usr/bin/gcc gcc /usr/bin/gcc-12 100

# Verificar versões
g++ --version      # deve mostrar 12.x ou superior
cmake --version    # deve mostrar 3.20 ou superior

# Clonar e compilar o Sintonia
git clone https://github.com/dobidu/sintonia.git
cd sintonia
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

### Qt6 (opcional — apenas para v2.4)

```bash
sudo apt install -y qt6-base-dev qt6-tools-dev
# Recompilar com Qt habilitado:
cmake -B build -DCMAKE_BUILD_TYPE=Debug -DSINTONIA_BUILD_QT=ON
```

---

## macOS (Homebrew)

```bash
# Instalar Homebrew se necessário: https://brew.sh
brew install cmake llvm ninja git

# Adicionar LLVM ao PATH (coloque no ~/.zshrc ou ~/.bash_profile)
export PATH="$(brew --prefix llvm)/bin:$PATH"

# Verificar
clang++ --version
cmake --version

# Clonar e compilar
git clone https://github.com/dobidu/sintonia.git
cd sintonia
cmake -B build -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER=clang++
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

### Qt6 no macOS

```bash
brew install qt@6
export CMAKE_PREFIX_PATH="$(brew --prefix qt@6)"
cmake -B build -DCMAKE_BUILD_TYPE=Debug -DSINTONIA_BUILD_QT=ON
```

---

## Windows (WSL2 — recomendado)

1. Instale o WSL2: `wsl --install` no PowerShell como Administrador.
2. Escolha Ubuntu 22.04 ou 24.04 na Microsoft Store.
3. Abra o terminal Ubuntu e siga as instruções da seção Ubuntu acima.
4. Use o VS Code com a extensão **Remote - WSL** para editar o código com IntelliSense.

### Windows nativo (não recomendado para a disciplina)

Instale o [MSYS2](https://www.msys2.org/) e use o terminal MINGW64:

```bash
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-ninja git
```

---

## Compilando com Sanitizers (modo Debug)

Os sanitizers detectam bugs em runtime que o compilador não pega:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug  # sanitizers ativos automaticamente
cmake --build build
./build/tests/sintonia_tests            # roda com ASan + UBSan
```

Se houver erro de sanitizer, a saída mostrará o arquivo, a linha e o tipo de bug.

---

## IDEs recomendadas

| IDE | Configuração |
|---|---|
| **VS Code** | Extensões: C/C++, CMake Tools, clangd |
| **CLion** | Suporte nativo a CMake — abrir a pasta raiz |
| **Vim/Neovim** | clangd como LSP + cmake-tools |

### VS Code — configuração mínima (`.vscode/settings.json`)

```json
{
    "cmake.buildDirectory": "${workspaceFolder}/build",
    "cmake.configureArgs": ["-DCMAKE_BUILD_TYPE=Debug"],
    "C_Cpp.default.compileCommands": "${workspaceFolder}/build/compile_commands.json",
    "clangd.arguments": ["--compile-commands-dir=${workspaceFolder}/build"]
}
```

Gerar `compile_commands.json` (necessário para clangd):

```bash
cmake -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
```

---

## Verificação rápida do ambiente

```bash
# Clone o repositório
git clone https://github.com/dobidu/sintonia.git && cd sintonia

# Build de verificação completo
cmake -B build -DCMAKE_BUILD_TYPE=Debug && cmake --build build --parallel && \
ctest --test-dir build --output-on-failure && \
echo "✅ Ambiente configurado com sucesso!"
```

Se a última linha aparecer verde, o ambiente está pronto.
