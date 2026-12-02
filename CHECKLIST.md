# Lista de tarefas

Atualizada em 02/12/2026. Esta lista acompanha a base original do projeto: **22 de 44 tarefas implementadas no código**.

- **Marcada:** há código e verificações locais no alcance descrito.
- **Desmarcada:** a tarefa ainda não foi concluída.
- **Testada no console:** nenhuma tarefa recebeu essa confirmação até agora.

Essa contagem não mede o quanto o produto final está pronto. Aumentar FPS, ampliar a compatibilidade e adicionar novos filtros são metas extras, detalhadas no [plano de desenvolvimento](ROADMAP.md), no [plano técnico de imagem](docs/IMAGE-QUALITY-CHECKLIST.md) e no [plano técnico de desempenho](docs/PERFORMANCE-CHECKLIST.md).

O objetivo é um único plugin para diferentes jogos. Os títulos citados abaixo são alvos de teste, não uma lista de melhorias já disponíveis. Consulte o [glossário](docs/GLOSSARIO.md) para entender as siglas.

## Base do projeto (5 de 6)

- [x] Organizar os arquivos e as pastas do projeto.
- [x] Preparar o uso do kit de desenvolvimento do Xbox 360, chamado SDK/XDK.
- [x] Compilar código para o processador do Xbox 360, chamado PowerPC.
- [x] Gerar o arquivo XEX da demonstração, aberta como aplicativo.
- [x] Gerar um XEX separado para o plugin do DashLaunch.
- [ ] Concluir a preparação E a validação no console. A conversão dos arquivos já passa nas verificações do PC; falta confirmar carregamento e convivência com outros plugins no Xbox.

## Processamento da imagem (4 de 9)

- [x] Escrever um filtro experimental de suavização de bordas, inspirado em FXAA.
- [x] Processar a imagem em duas etapas na demonstração separada.
- [ ] Acompanhar a apresentação dos quadros pelo sistema, chamada VdSwap, com funcionamento verificado.
- [ ] Acessar a imagem produzida pelos jogos.
- [ ] Aplicar a suavização aos jogos.
- [ ] Preservar e restaurar as configurações gráficas que o jogo estava usando.
- [x] Criar opções Low, Medium e High e seleção pelo controle na demonstração.
- [ ] Medir o impacto no console. O teste atual da demonstração conta quadros enviados para processamento; não mede FPS real de jogos nem tempo isolado da GPU.
- [x] Ajustar a imagem interna da demonstração até 1280x720. Uma saída maior, como 1080p, amplia essa imagem; renderizar em 1080p completo e alterar a resolução de jogos continuam pendentes.

## Menus, mensagens e preferências (4 de 7)

- [x] Criar uma janela de configurações com o sistema de mensagens do Xbox na demonstração.
- [x] Escrever as notificações nativas. Na demonstração elas começam desligadas; no plugin, a solicitação da mensagem de carregamento começa ligada. Falta confirmar a exibição no console.
- [ ] Adicionar uma opção XenosBoost360 dentro do Xbox Guide.
- [ ] Ligar e desligar o efeito gráfico durante outros jogos.
- [x] Salvar e carregar as preferências da demonstração, validar o arquivo e recuperar uma cópia anterior quando possível.
- [ ] Confirmar no console se as chamadas das notificações estão corretas e se as mensagens aparecem.
- [x] Carregar preferências por jogo e criar uma janela acionada ao abrir o Guide. Ainda não há item integrado ao Guide nem processamento da imagem dos jogos.

## Informações e registros de teste (8 de 15)

- [x] Consultar o código de identificação do jogo, chamado Title ID.
- [x] Consultar Media ID e números internos de versão; eles não confirmam sozinhos a atualização instalada.
- [x] Registrar a duração observada da sessão.
- [x] Registrar início e encerramento observados do jogo; uma checagem periódica pode perder eventos muito rápidos.
- [x] Gravar um sinal de atividade aproximadamente a cada cinco segundos.
- [x] Limitar o tamanho dos registros e manter uma cópia anterior, inclusive na demonstração.
- [x] Consultar a memória RAM disponível.
- [x] Consultar a resolução de saída de vídeo; ela não é necessariamente a resolução interna do jogo.
- [ ] Mostrar nomes de jogos confirmados.
- [ ] Medir o FPS real dos jogos.
- [ ] Identificar a resolução interna real dos jogos.
- [ ] Consultar as temperaturas de CPU e GPU.
- [ ] Medir o tempo de processamento da GPU.
- [ ] Identificar o número da atualização do jogo, chamado Title Update.
- [ ] Gerar diagnósticos avançados de travamentos.

## Testes e publicação (1 de 7)

- [x] Executar testes automáticos no PC para preferências, registros, arquivos de configuração e níveis do filtro.
- [ ] Testar a demonstração no Xbox 360.
- [ ] Testar o plugin no Xbox 360.
- [ ] Testar o uso junto de outros plugins.
- [ ] Completar a recuperação de falhas do plugin. A demonstração já desliga o filtro depois de uma saída incompleta e ignora o efeito em algumas falhas; travamentos completos da GPU e remoção do plugin em execução continuam sem solução validada.
- [ ] Testar sessões longas e trocas de jogo.
- [ ] Publicar a primeira versão Alpha.

## Próximas verificações

1. Seguir o [guia de instalação](docs/INSTALL-DASHLAUNCH.md) e conferir carregamento, mensagens, menu, preferências e registros no console.
2. Abrir a demonstração separadamente e comparar o filtro desligado e ligado em todos os níveis.
3. Fazer o filtro funcionar em um jogo com versão identificada e medir o resultado.
4. Repetir em outros motores gráficos e ampliar a compatibilidade do mesmo plugin.

Quem desenvolve pode executar `./validate.ps1` para repetir os testes e a compilação no PC. O relatório fica em `build/validation.txt`. Isso não substitui os testes no Xbox.

## Jogos previstos para testes

Todos os testes abaixo estão pendentes. Forza Horizon é a principal referência visual. Outras referências para pesquisa aparecem no [plano técnico de imagem](docs/IMAGE-QUALITY-CHECKLIST.md).

| Jogo | O que observar |
| --- | --- |
| GTA V | Fios, prédios e vegetação |
| Red Dead Redemption | Cercas, vegetação e objetos distantes |
| GTA IV | Prédios, sombras e veículos |
| Minecraft | Bordas dos blocos e objetos distantes |
| Forza Horizon | Carros, bordas da pista, cercas e montanhas |
| Far Cry 3 | Vegetação e cenário |
