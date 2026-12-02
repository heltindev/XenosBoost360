# Registros de teste e diagnóstico

Os **logs** são arquivos de texto que ajudam a entender o que o programa tentou fazer e onde ocorreu um problema. Eles não comprovam, sozinhos, que uma mensagem apareceu na tela ou que um efeito gráfico funcionou.

O código de registro está implementado. A gravação e o funcionamento no Xbox 360 ainda precisam ser confirmados.

## O que copiar depois de testar

Procure os arquivos abaixo na pasta `Hdd:/XenosBoost360/` do console e copie também as versões com `.previous` no nome, se existirem.

| Arquivo | O que ajuda a investigar |
| --- | --- |
| `Plugin.log` | Carregamento, tentativa de abrir o menu, pedidos de notificação e erros |
| `XenosBoost360.log` | Jogo observado, duração da sessão, mudanças de estado e sinais de atividade |
| `Titles.log` | Códigos do jogo, versões internas, memória disponível, saída de vídeo e preferências pedidas |

Cada arquivo mantém uma cópia anterior ao atingir cerca de **1 MiB**. O plugin não envia esses registros pela internet.

Junto dos arquivos, informe o jogo e sua versão, o que você fez, o que apareceu na tela e se houve travamento. Um registro que terminou de repente não identifica sozinho a causa do problema.

## Como ler as informações principais

| Texto ou informação | Significado |
| --- | --- |
| `Title ID` / `Media ID` | Códigos do jogo e da edição |
| `requested_aa` | Se foi pedido para ligar a suavização; não confirma aplicação |
| `Disabled` | Suavização desligada |
| `Unsupported` | O processamento pedido não tem suporte; é o resultado atual de pedir AA em jogos |
| `requested_profile` | Perfil salvo: Original, Performance ou Quality |
| `performance_state=unchanged` | O perfil Original mantém o comportamento do jogo |
| `performance_state=unsupported` | Ainda não há mudanças implementadas para o perfil Performance ou Quality |
| `game_fps=unknown` | O FPS do jogo não foi medido |
| Resolução de saída | Formato enviado à TV; não confirma a resolução interna do jogo |
| Versões internas | Números lidos do programa; não confirmam sozinhos o número do Title Update |

Nomes de jogos confirmados, FPS real, resolução interna, tempo da GPU, temperaturas e relatórios avançados de travamento ainda não estão disponíveis. Nos campos de métricas, zero quadros e tempo de GPU `-1` significam **medição indisponível**, não desempenho zero.

## Quando as informações são registradas

O plugin verifica o jogo aproximadamente a cada 100 milissegundos e grava dados/sinais de atividade aproximadamente a cada cinco segundos. Eventos muito rápidos podem não aparecer, e o tempo da sessão é o tempo observado pelo programa.

As mensagens de tela e o menu são solicitados por tarefas separadas. Os arquivos são gravados pela tarefa principal de fundo; não há gravação de arquivo dentro de uma rotina gráfica.

## Parar o registro

O arquivo `Hdd:/XenosBoost360/XenosBoost360.disable` pede que o trabalho de fundo pare. Para remover o plugin da memória, retire sua entrada no DashLaunch e reinicie. Veja [instalação e remoção](INSTALL-DASHLAUNCH.md).

## Para quem desenvolve

Os eventos estruturados são `boot`, `title_observed`, `title_end`, `state_changed`, `heartbeat` e `error`. Eles incluem tempo de execução, sequência, Title ID, duração observada e estado solicitado/confirmado.

Os testes de `test.ps1` usam dados artificiais para conferir a lógica. Não simulam o Xbox e não substituem medições no aparelho. Consulte [RESIDENT.md](RESIDENT.md) e [RESEARCH.md](RESEARCH.md) para os detalhes técnicos.
