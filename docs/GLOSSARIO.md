# Glossário do XenosBoost360

Explicações rápidas para acompanhar o projeto sem precisar conhecer programação.

| Termo | O que significa aqui |
| --- | --- |
| Plugin | Programa complementar que pode ficar carregado enquanto você usa o console. |
| DashLaunch | Ferramenta de consoles RGH/JTAG usada aqui para carregar o plugin automaticamente. |
| RGH/JTAG | Modificações que permitem executar este tipo de programa no Xbox 360. |
| Dashboard | Tela inicial ou interface principal do console. |
| Xbox Guide | Menu aberto pelo botão central Xbox do controle. |
| XEX | Tipo de arquivo executável do Xbox 360. A demonstração e o plugin têm o mesmo nome de arquivo, mas funções diferentes. |
| INI | Arquivo de texto que guarda opções como ligar mensagens ou escolher um perfil. |
| AA / anti-aliasing | Suavização das bordas para reduzir o aspecto de “escada”, chamado serrilhado. |
| FXAA / SMAA | Métodos de suavização que analisam a imagem. O filtro atual da demonstração é experimental e inspirado em FXAA. |
| MSAA | Suavização feita durante o desenho da cena, usando várias amostras por pixel nas bordas. Não é apenas um filtro aplicado à imagem pronta. |
| TAA / método temporal | Suavização que aproveita informações de outros quadros. Pode reduzir cintilação, mas precisa tratar movimento e rastros. |
| Alpha-to-coverage | Técnica que pode suavizar recortes como folhas e cercas quando a forma de desenhá-los permite. |
| AF / filtragem anisotrópica | Filtragem para preservar melhor texturas vistas de lado ou à distância, como o asfalto. |
| SSAA | Renderizar mais amostras ou uma imagem maior e reduzi-la depois. Pode ter custo alto de processamento. |
| DoF / profundidade de campo | Desfoque de partes fora de foco. É um efeito visual; não equivale a corrigir serrilhado. |
| FPS | Quadros por segundo. Mede quantas imagens são produzidas ou apresentadas por segundo, conforme o método de medição. |
| Frame time | Tempo de cada quadro. Variações grandes podem fazer o movimento parecer irregular. |
| Frame pacing | Regularidade com que os quadros chegam à tela. |
| Resolução interna | Tamanho da imagem que o jogo desenha antes de possíveis ampliações. |
| Resolução de saída | Formato de vídeo enviado à TV. Mudar essa opção não comprova que a resolução interna mudou. |
| CPU / GPU | Processador principal e processador gráfico do console. |
| RAM / eDRAM | Tipos de memória usados pelo console e pelo processamento gráfico. |
| Motor gráfico / engine | Sistema que o jogo usa para desenhar e organizar sua cena. |
| Framebuffer | Área de memória que contém uma imagem produzida pelo jogo. |
| Render adapter | Parte do código que permite acessar e processar a imagem corretamente em uma situação compatível. |
| Shader | Pequeno programa executado pelo processador gráfico, usado também para filtros. |
| Title ID / Media ID | Códigos usados para identificar o jogo e sua edição. |
| TU / Title Update | Atualização de um jogo. Uma alteração compatível com uma versão pode não funcionar em outra. |
| Patch | Alteração específica de comportamento; precisa ser adequada à versão do jogo. |
| Kernel | Parte central do sistema do console. Esta versão do projeto tem como alvo 2.0.17559.0. |
| SDK / XDK | Kit de desenvolvimento usado para compilar programas para o Xbox 360. |
| Compilar | Transformar o código-fonte em um arquivo que o aparelho pode executar. Compilar sem erros não prova funcionamento no console. |
| Log / registro | Arquivo de texto com informações de execução, pedidos e erros, usado para investigar os testes. |
| Benchmark | Teste de desempenho. O teste atual da demonstração não mede o FPS real de outros jogos. |
| Alpha | Versão inicial publicada para testes, com limitações conhecidas. |
| Unsupported / unavailable | Sem suporte ou indisponível. No plugin atual, pedir uma melhoria não faz essa melhoria existir. |

Voltar à [apresentação do projeto](../README.md) ou ao [plano de desenvolvimento](../ROADMAP.md).
