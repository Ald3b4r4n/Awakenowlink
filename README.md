# Awakenowlink

**Português** · [English](docs/readme/README.en.md) · [Español](docs/readme/README.es.md) · [简体中文](docs/readme/README.zh-Hans.md) · [日本語](docs/readme/README.ja.md) · [Deutsch](docs/readme/README.de.md) · [한국어](docs/readme/README.ko.md)

Port não oficial de *The Legend of Zelda: Link’s Awakening* (Nintendo Switch) para Android ARM64. O jogo é recompilado no próprio aparelho e roda nativamente. O APK inclui o launcher e o runtime. Para jogar, use os arquivos extraídos da sua própria cópia do jogo.

O Awakenowlink é baseado no [LAS Recomp](https://github.com/peiikai/LASRecomp), de Peiikai, hoje chamado ReAwakening. <!-- old-name-ok --> Ele amplia o projeto original, principalmente nas [trapaças](#o-que-muda-em-relação-ao-projeto-original).

[**Baixar o APK mais recente**](https://github.com/Ald3b4r4n/Awakenowlink/releases/latest)

![Link em uma masmorra, com os controles de toque na tela](docs/screenshots/gameplay.webp)

## O que muda em relação ao projeto original

A recompilação, o runtime e a base da versão Android vêm do projeto original. O Awakenowlink acrescenta:

- **Trapaças**
  - Vida infinita que bloqueia o dano; no original, os corações são recarregados depois do golpe.
  - Pulo duplo e *Moon Jump*, com botão na tela ou **ZL** no controle.
  - Carregamento instantâneo da espada na versão 1.0.0 do jogo.
  - Busca de itens por nome ou ID, com entrega direta no inventário.
  - Ajuste da quantidade de rupees e recarga de munição com um toque.
  - Painel dividido em Jogador, Combate, Movimento e Inventário, com acesso ao editor de save.
- **Vídeo.** Opção FSR 1 EASU, que amplia a imagem sem a etapa extra de nitidez, e exibição da temperatura da bateria e do estado térmico ao lado do FPS.
- **Interface.** Launcher com arte e animações próprias, menu do jogo redesenhado para Android e opacidade ajustável dos menus.
- **Preparação dos arquivos.** Recuperação do `build_info.txt` ausente na RomFS da versão 1.0.0.

## Capturas de tela

| Menu durante o jogo | Carregar um save |
|---|---|
| ![Barra de menu sobre o jogo](docs/screenshots/menu.webp) | ![Tela de carregamento do save](docs/screenshots/load-file.png) |
| **Trapaças: movimento** | **Trapaças: inventário** |
| ![Pulo duplo, Moon Jump e companheiro](docs/screenshots/cheats-movement.png) | ![Busca e adição de itens](docs/screenshots/cheats-inventory.png) |

## Instalação no Android

**Requisitos:** Android 11 ou superior, aparelho ARM64 com driver Vulkan 1.3 e espaço livre para copiar os arquivos e compilar o jogo. O launcher aceita as versões **1.0.0**, **1.0.1** e **1.1.0** do jogo.

### 1. Baixe e instale o APK

Abra a [versão mais recente no GitHub](https://github.com/Ald3b4r4n/Awakenowlink/releases/latest). Em **Assets**, baixe o arquivo `Awakenowlink-<versão>-arm64.apk` e abra-o no celular. Se o Android pedir, permita a instalação pela fonte que abriu o APK, como o navegador ou o gerenciador de arquivos, e confirme.

### 2. Copie os arquivos do jogo

No celular, crie uma pasta chamada **Awakenowlink**, por exemplo dentro de **Documentos**. Copie para ela as pastas extraídas `exefs` e `romfs`, com todo o conteúdo de ambas e da mesma versão do jogo. O launcher usa as duas pastas já extraídas.

```text
Documentos/
└── Awakenowlink/
    ├── exefs/
    └── romfs/
```

### 3. Selecione a pasta e prepare o jogo

1. Abra o Awakenowlink. Se a tela **Sistema** (*System*) ainda não estiver aberta, toque em **Preparar arquivos** (*Set up game files*) na tela inicial.
2. Toque em **Pasta dos arquivos do jogo** (*Game files folder*).
3. Abra a pasta **Awakenowlink**, onde aparecem juntas `exefs` e `romfs`, e toque em **Usar esta pasta** (*Use this folder*). Confirme o acesso se o Android pedir.
4. De volta ao launcher, toque em **Preparar arquivos do jogo** (*Set up game files*). Aguarde o app copiar e verificar os arquivos e compilar o jogo no aparelho. A preparação inicial pode levar alguns minutos.
5. Quando terminar, volte à tela inicial e toque em **Jogar** (*Play*). Você pode usar os controles de toque ou um controle conectado ao celular.

### Se a preparação falhar

- **O seletor não libera a pasta.** Abra a subpasta **Awakenowlink** até ver as duas pastas lado a lado. Se o Android bloquear o local, mova a pasta **Awakenowlink** para **Documentos** e selecione-a novamente.
- **Arquivos incompletos.** Confira se o conteúdo de `exefs` e `romfs` veio da mesma versão do jogo e se a cópia para o celular terminou. Corrija a pasta de origem no celular e rode **Preparar arquivos do jogo** de novo.
- **Aparece 3835 de 3836 arquivos na versão 1.0.0.** Atualize para a versão 0.2.2 do Awakenowlink ou superior. Ela tenta recuperar o arquivo ausente se a cópia importada ainda tiver `exefs/build_info.txt` válido. Se o erro persistir, copie o `build_info.txt` da RomFS da sua extração original para a pasta `romfs` no celular e repita a preparação.

## Atualizações

O launcher procura novas versões estáveis ao abrir. Para verificar manualmente, abra **Check for updates** no launcher. Quando houver uma atualização, confirme a instalação no Android. Você também pode baixar o APK público mais recente pelo GitHub e instalá-lo por cima da versão anterior para manter os saves e as configurações.

## Vídeo e trapaças

- **Vídeo.** Abra **Configurações → Vídeo** para ajustar a resolução dinâmica, a meta de FPS, o filtro bilinear, o FSR 1 EASU, o FSR 1 completo e o antisserrilhamento SMAA.
- **Trapaças.** Carregue um save e abra **Trapaças** (*Cheats*) no menu dentro do jogo. O painel oferece vida infinita, ajuste de rupees, busca e adição de itens, munição ilimitada e carregamento instantâneo da espada na versão 1.0.0 do jogo. Para o pulo duplo, pule com a Pena de Roc e toque em **Pulo** na tela ou pressione **ZL** no controle. Para o *Moon Jump*, segure **Pulo** ou **ZL** para subir, mesmo sem a pena.

## Controles e menus

- Em **Configurações → Toque → Tela**, use **Opacity** para ajustar os controles de toque de 15% a 100% e **Menu opacity** para ajustar os menus durante a partida de 50% a 100%. Valores menores deixam o jogo mais visível.
- Use o lápis no alto da tela para mover e redimensionar os botões. O direcional mantém o modo analógico ou digital escolhido nas configurações.
- Com uma partida carregada, abra **Trapaças → Editor de arquivo salvo** para editar o save ativo. O teleporte continua em **Teleporte**.
- A versão Android 0.2.6 inicia a campanha original. Os saves antigos do Randomizer ficam separados e não podem ser abertos nesta versão.

## Compilação e publicação

No Windows, o script gera um APK assinado com a arte pública em `dist/`. Após concluir a compilação, ele limpa os arquivos intermediários e mantém somente o APK recém-gerado na pasta. Para uma compilação personalizada, aponte explicitamente `AWAKENOWLINK_ART_DIR` para a pasta de arte local. Esse APK recebe o sufixo `-personal-arm64.apk`. Consulte o [guia de compilação para Android](docs/android.md) e a [arte original do projeto](android/artwork).

O envio de uma tag no formato `vMAJOR.MINOR.PATCH` aciona a compilação, a verificação e a publicação do APK assinado. As credenciais ficam nos segredos do repositório. As atualizações precisam manter o mesmo certificado de assinatura.

## Créditos e licença

Desenvolvimento do Awakenowlink por [Antonio Rafael (Ald3b4r4n)](https://github.com/Ald3b4r4n).

Baseado no [LAS Recomp](https://github.com/peiikai/LASRecomp), de Peiikai, distribuído sob a licença MIT. <!-- old-name-ok -->

Veja os [créditos completos](CREDITS.md), a [licença](LICENSE) e os [avisos de terceiros](THIRD-PARTY-NOTICES.txt).
