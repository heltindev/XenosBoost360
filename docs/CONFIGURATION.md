# Entendendo as configurações

As escolhas do plugin ficam em arquivos de texto com final **.ini**. Você pode abri-los em um editor de texto. Os nomes dos campos e os valores continuam em inglês e devem ser mantidos como nos exemplos.

**Nesta versão, escolher uma melhoria apenas salva uma preferência. O plugin ainda não aplica AA ou alterações de FPS aos jogos.**

## Onde ficam as escolhas

| Arquivo no console | Para que serve |
| --- | --- |
| `Hdd:/XenosBoost360/XenosBoost360.ini` | Preferências gerais, usadas quando não há um perfil válido para o jogo |
| `Hdd:/XenosBoost360/Titles/XXXXXXXX.ini` | Preferências de um jogo, identificado pelo seu Title ID de oito caracteres hexadecimais |

O menu atual salva as escolhas **do jogo aberto**. Para mudar as opções gerais, edite o arquivo principal. Um editor das opções gerais dentro do menu está planejado.

Cada perfil de jogo guarda uma cópia completa das opções, incluindo notificações e abertura do menu. Ele não guarda apenas o campo que você mudou. Se o perfil estiver ausente, são usadas as opções gerais; se estiver inválido, também são usadas as gerais e o erro é registrado.

## Exemplo das opções iniciais do plugin

```ini
[Graphics]
Enabled=false
Quality=Medium

[Interface]
Notifications=true

[Plugin]
OpenOnGuide=true
StartupNotification=true

[Performance]
Profile=Original
```

| Campo | Valores | O que significa |
| --- | --- | --- |
| `Graphics/Enabled` | `true` ou `false` | Pede para ligar ou desligar a suavização. Nos jogos, o processamento ainda está indisponível |
| `Graphics/Quality` | `Low`, `Medium`, `High` | Nível solicitado para o filtro de bordas: baixo, médio ou alto |
| `Interface/Notifications` | `true` ou `false` | Permite ou silencia as mensagens do plugin |
| `Plugin/OpenOnGuide` | `true` ou `false` | Permite abrir a janela do plugin ao pressionar o botão Xbox |
| `Plugin/StartupNotification` | `true` ou `false` | Permite a mensagem de carregamento; as notificações também precisam estar ligadas |
| `Performance/Profile` | `Original`, `Performance`, `Quality` | Preferência de manter o original, priorizar fluidez ou priorizar imagem |

`Graphics/Quality` é o nível do filtro. `Performance/Profile=Quality` é uma preferência mais geral para o jogo. São opções diferentes.

**Original** mantém o comportamento do jogo. **Performance** e **Quality** ainda não têm alterações de jogo implementadas. Nas mensagens/registros, podem aparecer como `unsupported`, ou seja, sem suporte nesta versão.

## E as opções da demonstração?

A demonstração usa o `XenosBoost360.ini` ao lado do próprio XEX, chamado `game:\XenosBoost360.ini` no código. Ela começa com AA desligado, qualidade Medium e notificações desligadas.

Os botões e a janela da demonstração salvam suas escolhas. O campo `Performance/Profile` é preservado no arquivo, mas não muda a cena de teste. Veja o [guia da demonstração](DEMO.md).

## Como funciona a recuperação do arquivo

Antes de substituir uma configuração, o programa grava e verifica um arquivo temporário. A última configuração válida também pode ficar em uma cópia com final **.bak**.

Se o arquivo principal estiver ausente ou inválido, o programa tenta carregar essa cópia. Se não conseguir recuperar as opções gerais, usa os valores iniciais. As escolhas de um jogo não devem passar para outro jogo por engano.

Na demonstração, um arquivo `XenosBoost360.running` deixado após uma saída incompleta faz a próxima abertura começar com o filtro desligado. Isso é uma medida de recuperação; não é um relatório completo de travamento.

## Detalhes para quem desenvolve

- Os três campos de `Graphics`/`Interface` são obrigatórios. Os campos de `Plugin` são opcionais e começam ligados; `Performance/Profile` é opcional e começa em `Original`.
- Valores não diferenciam maiúsculas de minúsculas. Os booleanos aceitam `true`/`false` ou `1`/`0`.
- Comentários, quebras de linha CRLF/LF, marca inicial UTF-8 e campos futuros desconhecidos são aceitos.
- Valores conhecidos inválidos, campos conhecidos repetidos, bytes NUL, linhas grandes, arquivos acima de 8 KiB ou campos obrigatórios ausentes são rejeitados sem carregar apenas parte das opções.
- A gravação verifica um arquivo `.tmp`, usa substituição com `MoveFileExA` e mantém `.bak`. O código usa um único responsável por gravação e não cria a pasta principal implicitamente; o plugin prepara suas pastas ao iniciar.
- O plugin relê configurações aproximadamente a cada cinco segundos e nas mudanças observadas de jogo. Os testes de PC verificam validação e recuperação; a gravação no console ainda precisa de testes.
- Os códigos em `Titles.log` são: 0 carregado, 1 recuperado, 2 ausente, 3 inválido e 4 erro de leitura/gravação.

Veja também [instalação](INSTALL-DASHLAUNCH.md), [registros](DIAGNOSTICS.md) e [glossário](GLOSSARIO.md).
