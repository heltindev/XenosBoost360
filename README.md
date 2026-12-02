# XenosBoost360

Um projeto para melhorar a imagem e buscar mais fluidez nos jogos do Xbox 360.

A ideia é instalar **um único plugin no DashLaunch** e usá-lo em diferentes jogos, com uma configuração geral e ajustes individuais quando necessário. Plugin é um programa que fica carregado enquanto você usa o console.

**O projeto está em desenvolvimento. A versão atual ainda não melhora os gráficos nem aumenta o FPS dos jogos.** Já existe uma base de menus, configurações e registros de teste. Essa base foi compilada no computador, mas ainda precisa ser testada em um Xbox 360 real.

## O que queremos melhorar

- **Menos serrilhado:** suavizar os “degraus” nas bordas de carros, prédios e outros objetos.
- **Cenário distante mais estável:** reduzir o efeito de detalhes piscando em fios, cercas e vegetação durante o movimento.
- **Mais fluidez, quando possível:** buscar mais quadros por segundo ou menos quedas, com ajustes compatíveis com cada jogo.
- **Uso simples:** instalar uma vez e controlar as opções pelo próprio console.

Forza Horizon é a principal referência visual do projeto. Os jogos citados nos documentos são exemplos para estudo e testes; ainda não existe uma lista de jogos com melhorias comprovadas pelo plugin.

## O que já existe e o que falta

“Implementado” significa que o código foi escrito e passou pelas verificações locais indicadas. O funcionamento no console continua sem confirmação.

| Parte | Situação atual |
| --- | --- |
| Plugin para carregar pelo DashLaunch | Compilado; falta testar no console |
| Janela de configurações ao abrir o botão Xbox/Guide | Implementada; falta confirmar se aparece e funciona corretamente |
| Salvar preferências gerais e por jogo | Implementado; falta testar a gravação no console |
| Mensagens de carregamento e arquivos de registro | Implementados; falta validar no console |
| Demonstração separada do filtro de imagem | Compilada; falta testar no console |
| Aplicar o filtro à imagem dos jogos | Ainda não implementado |
| Aumentar FPS ou alterar efeitos dos jogos | Ainda não implementado |
| Compatibilidade ampla entre jogos | Objetivo; ainda não comprovada |
| Opção própria dentro do menu original do Xbox Guide | Pendente; hoje há apenas uma janela acionada ao abrir o Guide |

Escolher **Performance**, **Quality** ou solicitar AA no menu apenas salva uma preferência nesta versão. Isso ainda não aplica uma melhoria ao jogo.

## Em qual Xbox funciona?

Esta versão foi feita para **Xbox 360 desbloqueado com RGH/JTAG e DashLaunch**, com sistema **2.0.17559.0** e HD interno para guardar configurações e registros.

O plugin não funciona em um Xbox 360 original/travado. Emuladores, aplicativos caseiros e jogos do primeiro Xbox precisam de testes separados.

## Vai funcionar em todos os jogos?

Esse é o objetivo de compatibilidade: um plugin para diferentes jogos e motores gráficos, que são os sistemas usados para desenhar cada jogo.

Primeiro precisamos fazer o filtro funcionar em um jogo e depois comprovar que a mesma solução funciona em outros. Se uma situação não for compatível, o plano é manter a imagem original e informar isso.

Desbloquear FPS, mudar a resolução interna e alterar sombras ou efeitos depende de suporte à versão exata de cada jogo. Esses ajustes poderão fazer parte do mesmo plugin. **Não há promessa de 60 FPS em todos os jogos.** Melhorar a imagem também pode consumir mais processamento; será preciso medir o resultado de cada opção.

## Por onde começar

| Quero… | Leia |
| --- | --- |
| Entender os próximos passos | [Plano de desenvolvimento](ROADMAP.md) |
| Ver as tarefas feitas e pendentes | [Lista de tarefas](CHECKLIST.md) |
| Preparar um teste no console | [Instalação pelo DashLaunch](docs/INSTALL-DASHLAUNCH.md) |
| Entender as opções do menu | [Configurações](docs/CONFIGURATION.md) |
| Saber o que enviar depois de um teste | [Registros e diagnóstico](docs/DIAGNOSTICS.md) |
| Testar a demonstração separada | [Guia da demonstração](docs/DEMO.md) |
| Entender uma sigla | [Glossário](docs/GLOSSARIO.md) |

## Qual arquivo é o plugin?

| Arquivo gerado no computador | Para que serve |
| --- | --- |
| `Release/RGH/Resident/XenosBoost360.xex` | Plugin usado pelo DashLaunch |
| `Release/XenosBoost360-DashLaunch-Xbox360-test.zip` | Pacote local de teste com plugin, configurações e instruções |
| `Release/RGH/Demo/XenosBoost360.xex` | Demonstração aberta como aplicativo; não deve ocupar um slot de plugin |

Esses arquivos são gerados ao compilar o projeto e não ficam no código-fonte do GitHub. O pacote atual serve para testar a base do plugin; não é uma versão final com melhorias gráficas prontas.
O ZIP inclui um `README.md` de início rápido em português, as instruções e um exemplo atualizado das configurações. Esse texto também pode ser lido no [guia do pacote de teste](docs/TEST-PACKAGE.md).

O passo a passo completo está no [guia de instalação](docs/INSTALL-DASHLAUNCH.md). Os arquivos usam o nome XenosBoost360; o nome anterior do projeto era XenosAA.

## Para quem vai desenvolver

Abra [XenosBoost360.sln](XenosBoost360.sln) no Visual Studio 2010, com o SDK do Xbox 360 obtido legalmente, e selecione `Release | Xbox 360`.

- [Como compilar e verificar](docs/BUILD.md)
- [Configuração do Visual Studio](docs/VISUAL-STUDIO-2010.md)
- [Como contribuir e onde está cada parte do código](CONTRIBUTING.md)
- [Como planejamos o funcionamento](docs/ARCHITECTURE.md)
- [Pesquisa sobre imagem e serrilhado](docs/IMAGE-QUALITY-CHECKLIST.md)
- [Pesquisa sobre FPS e desempenho](docs/PERFORMANCE-CHECKLIST.md)
- [Fontes técnicas consultadas](docs/RESEARCH.md)

Os guias de uso estão em português. Os nomes das opções do programa, o código e parte das referências técnicas continuam em inglês.

## Licença

Veja [LICENSE](LICENSE). Componentes de outros autores mantêm suas próprias licenças.
