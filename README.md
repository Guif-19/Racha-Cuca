# Racha Cuca — C++ / OpenCV

Formato de histórico: `RC216-L7`  
Identificador: `RC216_VERIFICACAO = 2026`

## Requisitos
- C++17
- CMake 3.16 ou superior
- OpenCV (módulos core, imgproc, imgcodecs e highgui)

## Compilar
Na pasta do projeto:

```bash
cmake -S . -B build
cmake --build build --config Release
```

No Windows, o executável normalmente ficará em `build/Release/RachaCuca.exe`
(quando usado Visual Studio) ou `build/RachaCuca.exe` (outros geradores).

Nesta máquina, a compilação Windows está em `build-win/RachaCuca.exe`. Execute
`run.bat "C:\caminho\imagem.png"` para carregar as DLLs do MSYS2 e abrir o jogo.

## Executar
Passe o caminho de uma imagem como argumento:

```bash
RachaCuca.exe "C:/imagens/lena.png"
```

Ou execute sem argumento e informe o caminho no terminal. Depois informe N entre 2 e 6.

## Controles
- Clique em uma peça adjacente ao espaço vazio: move a peça.
- `S`: embaralhar com movimentos legais.
- `Espaço`: calcular uma solução.
- `D`: avançar uma etapa da solução.
- `A`: desfazer.
- `R`: refazer pelo primeiro ramo disponível.
- `E`: exportar a árvore para `historico_rc216.txt`.
- `I`: importar a árvore do arquivo acima.
- `ESC`: sair.

## Observações técnicas importantes
- O embaralhamento parte do estado resolvido e executa movimentos legais; assim, a configuração gerada é solucionável.
- O solucionador usa IDA* com distância Manhattan. Para tabuleiros grandes ou embaralhamentos profundos, a busca pode demorar ou atingir o limite configurado.
- A busca ocorre em segundo plano e termina após cinco segundos ou ao atingir 100 movimentos. Se o tabuleiro mudar durante a busca, o resultado antigo é descartado.
- O histórico mantém ramos alternativos em memória e exporta/importa a árvore.
- A reprodução é feita avançando manualmente com `D`; esta versão não possui temporizador de animação automática.
- A imagem é dividida usando limites inteiros proporcionais, incluindo imagens cujas dimensões não são múltiplas de N.
- O recorte inferior direito não é criado, conforme o enunciado.
- A imagem deve ter pelo menos N pixels de largura e altura.
- Para executar os testes: `ctest --test-dir build --output-on-failure`.
