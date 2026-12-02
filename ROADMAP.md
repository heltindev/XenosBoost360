# Plano de desenvolvimento

A meta do XenosBoost360 é ter **um plugin instalado uma vez no DashLaunch**, capaz de oferecer melhorias de imagem e opções de desempenho em diferentes jogos.

**Hoje ainda não há melhoria aplicada aos jogos.** A base foi compilada no computador; os testes no Xbox 360 real continuam pendentes.

Na [lista da base original](CHECKLIST.md), 22 de 44 tarefas estão implementadas no código. Isso não significa que metade do produto final esteja pronta: as tarefas têm tamanhos diferentes, e as novas metas de imagem, FPS e compatibilidade são acompanhadas à parte.

## 1. Confirmar que a base funciona no console

Já existem código de carregamento, menus, preferências, mensagens e registros. Precisamos verificar tudo no aparelho.

- [ ] Testar o plugin e a demonstração separados.
- [ ] Confirmar carregamento, mensagens, abertura do menu e uso do controle.
- [ ] Confirmar que as preferências são salvas e recuperadas após reiniciar.
- [ ] Testar várias trocas de jogo, sessões longas e uso com outros plugins.
- [ ] Verificar os arquivos de registro e o comportamento quando uma operação falha.

## 2. Fazer o filtro funcionar dentro de um jogo

A demonstração desenha sua própria cena. Para melhorar um jogo, o plugin precisa acessar a imagem que ele produz e devolvê-la corretamente à tela.

- [ ] Capturar a imagem de um jogo de teste, com versão identificada.
- [ ] Aplicar o filtro sem alterar incorretamente a forma como o jogo desenha.
- [ ] Ligar e desligar o efeito e confirmar que o estado mostrado no menu é verdadeiro.
- [ ] Comparar imagem, tempo de cada quadro e uso de memória com o filtro ligado e desligado.
- [ ] Manter a imagem original quando o processamento não for compatível ou falhar.

## 3. Ampliar para diferentes jogos

O primeiro jogo será uma etapa de teste. O objetivo continua sendo uma solução compartilhada entre diferentes jogos e motores gráficos.

- [ ] Reutilizar o acesso à imagem em jogos com motores gráficos distintos.
- [ ] Detectar quais situações o filtro consegue tratar corretamente.
- [ ] Adicionar ao menu a edição das preferências gerais e manter exceções opcionais por jogo.
- [ ] Testar jogos 2D, 3D, de disco e digitais, com diferentes resoluções.
- [ ] Avaliar aplicativos caseiros, emuladores e jogos do primeiro Xbox separadamente.

Os ajustes específicos de cada jogo deverão ficar dentro do mesmo plugin. Veja os [detalhes de compatibilidade](docs/ARCHITECTURE.md#universal-installation-and-broad-game-compatibility).

## 4. Melhorar a imagem sem perder detalhes demais

Forza Horizon é a referência visual preferida: observar carros, cercas, vegetação e montanhas com a câmera em movimento.

- [ ] Fazer o filtro atual funcionar antes de adicionar novos métodos.
- [ ] Estudar a filtragem de texturas de chão e paredes distantes, chamada AF.
- [ ] Estudar SMAA, uma técnica de suavização de bordas.
- [ ] Avaliar métodos temporais, que usam informações de outros quadros para reduzir cintilação.
- [ ] Avaliar MSAA 2x/4x, suavização de vegetação e combinações com filtros, quando o jogo permitir.
- [ ] Tratar renderização em resolução maior como experimento de custo elevado.
- [ ] Manter desfoque de profundidade opcional e separado da suavização de serrilhado.
- [ ] Medir nitidez, borrão, rastros, leitura do menu e custo em FPS de cada alternativa.

Todos esses novos métodos continuam em pesquisa. As tarefas e fontes estão no [plano técnico de imagem](docs/IMAGE-QUALITY-CHECKLIST.md).

## 5. Buscar mais fluidez em jogos compatíveis

As páginas **Graphics / AA** e **Performance / FPS** já estão no código. Os perfis **Original**, **Performance** e **Quality** ainda só guardam preferências.

- [ ] Medir o FPS real e a regularidade dos quadros dos jogos.
- [ ] Identificar a versão exata de cada jogo antes de aplicar uma alteração.
- [ ] Criar mudanças verificadas para limites de FPS e apresentação dos quadros.
- [ ] Reduzir resolução interna, sombras, AA do próprio jogo ou motion blur onde houver suporte.
- [ ] Mostrar quais alterações foram realmente aplicadas e permitir voltar ao comportamento original.
- [ ] Confirmar que física, velocidade do jogo, áudio e controles continuam corretos.

Não existe modo universal de 60 FPS. Overclock fica como pesquisa separada; a versão atual não altera frequências, voltagens, SMC ou NAND.

As notas para consoles originais, como testes de saída de vídeo e armazenamento, são informações para estudo: o plugin exige RGH/JTAG. Veja o [plano técnico de desempenho](docs/PERFORMANCE-CHECKLIST.md).

## 6. Completar a interface e as informações de teste

- [ ] Criar uma opção própria dentro do Xbox Guide; a janela atual não é esse menu integrado.
- [ ] Confirmar as mensagens nativas no console.
- [ ] Obter nomes de jogos, atualização instalada, resolução interna e temperaturas com dados verificados.
- [ ] Medir o custo gráfico e melhorar o registro de falhas e a recuperação.

## 7. Preparar uma primeira versão pública de testes

- [ ] Executar a [lista de jogos de teste](CHECKLIST.md#jogos-previstos-para-testes).
- [ ] Corrigir problemas e otimizar com base em medições do console.
- [ ] Publicar uma versão Alpha somente depois de ter resultados reais e limites de compatibilidade documentados.

Para entender as siglas, use o [glossário](docs/GLOSSARIO.md).
