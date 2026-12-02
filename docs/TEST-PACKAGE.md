# XenosBoost360 — leia antes de testar

Este é um pacote experimental para Xbox 360 com RGH/JTAG, DashLaunch, sistema 2.0.17559.0 e HD interno.

**A versão atual ainda não melhora os gráficos nem aumenta o FPS dos jogos.** O teste é para conferir carregamento, janela de configurações, preferências e registros. O funcionamento no console ainda não foi validado.

## Arquivos deste pacote

| Arquivo | Para que serve |
| --- | --- |
| `XenosBoost360.xex` | Plugin preparado para carregar pelo DashLaunch |
| `XenosBoost360.ini` | Preferências incluídas no pacote |
| `XenosBoost360.example.ini` | Exemplo atualizado das opções iniciais |
| `launch.example.ini` | Exemplo de entrada; não substitui seu launch.ini inteiro |
| `INSTALL-DASHLAUNCH.md` | Passo a passo de instalação e remoção |

Este pacote contém o plugin. A demonstração separada não está incluída aqui.

## Instalação resumida

1. Guarde uma cópia do `launch.ini` usado no console.
2. Copie o XEX e o INI para `Hdd:/XenosBoost360/`.
3. No DashLaunch, abra **Plugins**, escolha um slot vazio e selecione `Hdd:/XenosBoost360/XenosBoost360.xex`.
4. Salve o arquivo de configuração e reinicie o console.
5. Confira se aparecem a mensagem de carregamento e a janela ao pressionar o botão Xbox. Esses comportamentos ainda precisam ser confirmados em teste real.

O menu apenas guarda pedidos de melhoria nesta versão. Escolher Performance ou ligar AA não comprova que o jogo foi alterado.

## Guias completos

Os links abaixo abrem a documentação do projeto no GitHub:

- [Apresentação do projeto](https://github.com/heltindev/XenosBoost360/blob/main/README.md)
- [Instalação e remoção](https://github.com/heltindev/XenosBoost360/blob/main/docs/INSTALL-DASHLAUNCH.md)
- [Entender as configurações](https://github.com/heltindev/XenosBoost360/blob/main/docs/CONFIGURATION.md)
- [Coletar os registros de teste](https://github.com/heltindev/XenosBoost360/blob/main/docs/DIAGNOSTICS.md)
- [Glossário](https://github.com/heltindev/XenosBoost360/blob/main/docs/GLOSSARIO.md)

Para parar o trabalho de fundo, crie `Hdd:/XenosBoost360/XenosBoost360.disable`. Para retirar o plugin da memória, remova sua entrada no DashLaunch e reinicie. O guia de instalação explica também a migração do nome antigo XenosAA.
