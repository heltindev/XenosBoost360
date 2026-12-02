# Demonstração do filtro de imagem

A demonstração é um **aplicativo separado**, que desenha uma cena de teste própria. Ela ajuda a comparar o filtro desligado e ligado antes de tentar usá-lo em jogos.

**Não selecione o arquivo da demonstração como plugin do DashLaunch.** Ela não modifica outros jogos. Foi compilada no computador, mas ainda não foi testada no console.

## Como preparar

Quem compila o projeto gera o arquivo `Release/RGH/Demo/XenosBoost360.xex`, junto das configurações. Copie a pasta Demo completa para uma pasta gravável do console e abra o XEX manualmente como aplicativo.

O arquivo `Release/XenosBoost360.xex` é a saída original da compilação pelo SDK. O processo de preparação para RGH gera uma cópia separada na pasta indicada acima. Veja [como compilar](BUILD.md) se precisar gerar os arquivos.

## Botões do controle

| Botão | Ação |
| --- | --- |
| A | Pedir para ligar ou desligar o filtro da demonstração |
| Direcional esquerda/direita | Trocar entre Low, Medium e High |
| Y | Abrir a janela de configurações |
| X | Ligar/desligar as notificações experimentais; começam desligadas |
| Back | Restaurar as opções iniciais e salvar |
| Start | Executar a comparação de desempenho de 32 segundos |
| B | Sair; também cancela o teste de desempenho e sai |

As opções são salvas ao lado do XEX. Durante a comparação de desempenho, somente B fica disponível; suas preferências são mantidas e retomadas depois.

## O que observar

1. Compare bordas, fios e cercas com o filtro desligado e ligado.
2. Experimente os três níveis e observe serrilhado, nitidez e borrão.
3. Feche e abra a demonstração para conferir as preferências salvas.
4. Abra e feche a janela e confira as mensagens, quando habilitadas.
5. Execute o teste completo e copie os registros.

Um filtro pode suavizar bordas e também consumir processamento ou apagar detalhes. Precisamos ver e medir o resultado no console.

## Como entender o teste de desempenho

O teste passa oito segundos em cada etapa: desligado, Low, Medium e High. Em cada etapa, dois segundos são de preparação e seis de medição.

O resultado conta **quadros enviados para processamento por segundo**. Ele inclui o trabalho da demonstração e da apresentação da imagem; **não é o FPS real de outros jogos nem uma medida isolada do tempo da GPU**.

Falhas do filtro invalidam o resultado. Um teste cancelado ou incompleto não serve como comparação completa.

## Onde ficam os registros

Na mesma pasta do XEX:

- `XenosBoost360.log` e `XenosBoost360.previous.log`: eventos e estados.
- `XenosBoost360_demo.txt` e `XenosBoost360_demo.previous.txt`: detalhes, preferências, erros e resultados.

Cada registro é limitado a cerca de 1 MiB antes de guardar a cópia anterior. Consulte [configurações e recuperação](CONFIGURATION.md).

## Detalhes técnicos

A cena é desenhada e depois copiada para uma textura por Resolve. Quando solicitado, o filtro desenha uma segunda etapa na GPU. Low usa critérios de contraste mais restritos e duas amostras direcionais; Medium/High usam uma área maior e quatro amostras.

O filtro é uma implementação experimental própria, não o NVIDIA FXAA 3.11. A imagem interna fica limitada a 1280x720; saídas maiores usam ampliação. O registro distingue os dois tamanhos.

Consultas de conclusão da GPU permitem confirmar que os comandos enviados terminaram antes de marcar o filtro da demonstração como Active. Isso não comprova qualidade visível nem compatibilidade de um jogo. Falhas de recursos/consultas fazem o programa ignorar o filtro; não há recuperação completa validada contra travamentos da GPU.

A demonstração controla seu próprio dispositivo gráfico. Preservar o estado gráfico de outro jogo ainda está pendente. Notificações usam uma chamada nativa experimental (`xam` 656), cuja assinatura e exibição precisam ser confirmadas no console. A janela não é uma entrada integrada ao Guide.
