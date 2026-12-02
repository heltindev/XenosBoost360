# Como preparar um teste pelo DashLaunch

Este guia é para quem já possui um **Xbox 360 com RGH/JTAG e DashLaunch**. A versão atual tem como alvo o sistema **2.0.17559.0** e usa o HD interno para guardar preferências e registros.

**O pacote ainda é experimental. Ele serve para testar carregamento, menus e registros; ainda não melhora a imagem nem aumenta o FPS dos jogos. O funcionamento no console ainda precisa ser confirmado.**

Se alguma palavra for desconhecida, consulte o [glossário](GLOSSARIO.md).

## 1. Escolher o arquivo certo

No computador, o pacote gerado pelo projeto fica em `Release/XenosBoost360-DashLaunch-Xbox360-test.zip`.

| Arquivo ou pasta | Uso |
| --- | --- |
| `Release/RGH/Resident/XenosBoost360.xex` | É o plugin para selecionar no DashLaunch |
| `Release/RGH/Resident/XenosBoost360.ini` | Guarda as preferências do plugin |
| `Release/RGH/Demo/XenosBoost360.xex` | É a demonstração separada; abra como aplicativo e não a selecione como plugin |
| `launch.example.ini` | Exemplo de uma entrada; não substitui seu arquivo completo |

A pasta **Resident** identifica a versão que fica carregada em segundo plano. Mesmo tendo o mesmo nome, o XEX da pasta **Demo** tem outra função.

## 2. Copiar e selecionar o plugin

1. Guarde uma cópia do `launch.ini` que você já usa no console.
2. Crie a pasta `Hdd:/XenosBoost360/` no HD interno do Xbox.
3. Copie para ela o `XenosBoost360.xex` da pasta **Resident** e o `XenosBoost360.ini` correspondente.
4. Abra o DashLaunch e entre em **Plugins**.
5. Escolha um slot vazio entre `plugin1` e `plugin5` e selecione `Hdd:/XenosBoost360/XenosBoost360.xex`.
6. Salve o seu `launch.ini` com essa entrada e reinicie o console.

Se todos os slots estiverem ocupados, será necessário decidir qual plugin manter antes de adicionar este. Não substitua uma entrada sem identificar o que ela carrega.

Para quem edita o arquivo manualmente, este exemplo só vale se `plugin5` estiver vazio:

```ini
[Plugins]
plugin5 = Hdd:\XenosBoost360\XenosBoost360.xex
```

Adicione a entrada ao arquivo existente. Não troque o seu `launch.ini` inteiro pelo exemplo. A compilação no PC não faz essa instalação automaticamente.

## 3. O que conferir no primeiro teste

O código foi preparado para criar a pasta de preferências/registros e solicitar uma mensagem depois que um jogo ou aplicativo estiver em execução:

> XenosBoost360 loaded. Game AA/FPS patches unavailable.

A mensagem significa: “XenosBoost360 carregado. Melhorias de AA/FPS indisponíveis”. Ela não confirma melhoria gráfica ou de desempenho.

Ao pressionar o botão central **Xbox/Guide**, o plugin tenta abrir uma janela própria com estas páginas:

| Página | O que permite fazer nesta versão |
| --- | --- |
| `Graphics / AA` | Salvar o pedido de suavização e escolher Low, Medium ou High |
| `Performance / FPS` | Salvar Original, Performance ou Quality e consultar opções planejadas |

O menu salva as escolhas para o jogo aberto. **Os efeitos ainda não são aplicados.** A janela é acionada ao abrir o Guide; ainda não há uma opção XenosBoost360 integrada ao menu original do Xbox.

Precisamos confirmar no console se as mensagens e a janela aparecem, se o controle funciona e se os arquivos são gravados. Depois do teste, copie os registros indicados no [guia de diagnóstico](DIAGNOSTICS.md).

## 4. Ajustes básicos

As opções ficam em `Hdd:/XenosBoost360/XenosBoost360.ini`.

| Opção | Significado |
| --- | --- |
| `OpenOnGuide=true` | Permite a tentativa de abrir a janela ao pressionar o botão Xbox |
| `StartupNotification=true` | Permite a mensagem de carregamento |
| `Notifications=true` | Permite as mensagens do plugin |
| `Profile=Original` | Mantém a preferência inicial de comportamento original |

Troque `true` por `false` para desligar a opção correspondente. Para entender todos os campos e as preferências por jogo, leia [Configurações](CONFIGURATION.md).

## 5. Parar ou remover o plugin

Para pedir que o trabalho em segundo plano pare, crie um arquivo vazio chamado `XenosBoost360.disable` em `Hdd:/XenosBoost360/`. O código verifica esse arquivo periodicamente.

Para retirar o plugin da memória, remova a entrada correspondente no DashLaunch e reinicie. Remover apenas o arquivo de bloqueio não reinicia o trabalho que já parou; é necessário reiniciar o console. A remoção completa do plugin durante a execução não tem suporte.

## 6. Se você usava XenosAA

1. Crie a nova pasta `Hdd:/XenosBoost360/` e copie o plugin novo.
2. Para manter preferências, copie `Hdd:/XenosAA/XenosAA.ini` com o novo nome `Hdd:/XenosBoost360/XenosBoost360.ini`.
3. Se houver uma cópia de recuperação `XenosAA.ini.bak`, copie-a como `XenosBoost360.ini.bak`.
4. Copie também a pasta `Titles`, com os arquivos e suas cópias de recuperação.
5. Troque a entrada antiga no DashLaunch pelo caminho do plugin novo. Carregue apenas uma das versões.

Arquivos antigos de configuração são aceitos. Se não houver `Performance/Profile`, a preferência usada será `Original`. A migração não é automática. Para manter o plugin parado, crie o novo arquivo `XenosBoost360.disable` antes de iniciar.

## Detalhes para quem desenvolve

O arquivo do plugin é uma DLL de sistema para PowerPC, com endereço-base atual `0x91C00000`. Compilação e formato Retail/sem criptografia foram verificados no PC; carregamento, conflitos de endereço, tarefas em segundo plano, notificações e navegação ainda precisam de testes reais.

O projeto não instala alterações em jogos, NAND, permissões de notificação ou arquivos originais do Guide. Veja [como o plugin funciona](RESIDENT.md) e as [fontes técnicas](RESEARCH.md).
