# OpenCode Wallpaper — release repo

Este repositório serve para distribuir **um único executável** que instala o fundo do OpenCode e se atualiza sozinho.

## Ficheiros

- `OpenCode Wallpaper.exe` — o executável único (~112 MB, inclui ffmpeg para vídeo); **não está no git** (excede o limite de 100 MB do GitHub) — é publicado nas **Releases**; fica sempre onde foi descarregado
- `LEIA-ME.txt` — instruções para o utilizador final
- As dependências são instaladas em `%LOCALAPPDATA%\Wallpaper OpenCode` (nunca ao lado do exe)
- O exe usa o ícone oficial do OpenCode (no ficheiro, na interface e na barra de tarefas)
- Como o OpenCode não carrega plugins de caminhos com espaços, é criado o alias sem espaços `%LOCALAPPDATA%\WallpaperOpenCode` (junção) que aponta para a pasta com o nome bonito
- `source/` — código-fonte C, recursos, plugin e DLLs WebP
- `.github/workflows/release.yml` — cria a release quando faz push de uma tag `v*`

## Antes de publicar (uma vez)

O repositório já está configurado:

```c
#define UPDATE_REPO L"rodrisoares03/Wallpaper-OpenCode"
```

URL: https://github.com/rodrisoares03/Wallpaper-OpenCode

2. Para gerar o exe localmente (precisa do `ffmpeg.exe` em `source/vendor/`):

   ```bat
   cd source
   build-single.bat
   ```

3. Faça commit e push. O workflow `release.yml` compila o exe num runner do GitHub e anexa-o à release ao receber uma tag `v*`.

## Como usar

1. Descarregar **apenas `OpenCode Wallpaper.exe`** e executá-lo (ele fica onde foi descarregado).
2. Escolher a imagem: a pré-visualização atualiza logo; o fundo só muda ao clicar em **Aplicar fundo**. Para vídeo, a primeira frame aparece imediatamente e a conversão corre em segundo plano.
3. O exe mostra apenas uma confirmação: **Fundo alterado com sucesso**. Não é preciso reiniciar — o OpenCode aplica a imagem sozinho em segundos.

## Funções da app

- Pré-visualização em tempo real com simulação da interface do OpenCode
- Modos de enquadramento: PREENCHER / AJUSTAR / ESTICAR
- Escurecimento da imagem e tema claro/escuro (segue o Windows)
- Notificações ricas com ícone, título, mensagem e barra de tempo
- Ícone na bandeja: duplo clique abre o painel, botão direito mostra apenas **Sair**
- Histórico das últimas 8 imagens (`wallpaper-history.txt`) + atalho `H`
- **Slideshow**: troca automática (botão *SLIDESHOW* ou tecla `S`); **botão direito no SLIDESHOW** abre opções — intervalo 5/10/30/60 s, ordem sequencial/aleatória, FPS e resolução de vídeo, iniciar minimizado, atalho global, fundo por horário, reparar, abrir pasta, copiar caminho, remover do histórico e selecionar até 10 imagens
- **Enquadramento**: PREENCHER / AJUSTAR / ESTICAR / CENTRAR / LADRILHAR
- **Tonalidade**: 4 níveis de escurecimento
- **Configurações persistidas** em `settings.txt`
- **Saturação** ajustável (50/100/150/200%) e **cor de destaque extraída da imagem**
- **Sincronização com o tema do Windows** (desligada por omissão; reage apenas ao tema real do sistema, não ao botão sol/lua da app), **notificações nativas**, **log de alterações**, **reverter versão** e **desinstalar** (limpa config)
- Conversão de vídeo em **segundo plano** — a interface não congela
- **Atalhos**: `Ctrl+O`, `Enter`, `S`, `H`, `F`, `C`, `I`, `R`, `Esc` e global `Ctrl+Alt+W`
- **Animações e vídeo**: GIF / WebP animados são usados tal qual; **MP4, WEBM, MOV, AVI, MKV e M4V são convertidos para WebP animado** com o ffmpeg incluído e rodam como fundo

## Como funciona a atualização

No arranque, o exe consulta:

```
https://api.github.com/repos/<UPDATE_REPO>/releases/latest
```

Se `tag_name` for mais recente que `1.0.0`, procura o asset chamado `OpenCode Wallpaper.exe`, descarrega-o, renomeia o exe atual para `.old`, coloca o novo no lugar e reinicia. O `.old` é apagado no arranque seguinte. O utilizador **não reinstala nada**.

## Fazer deploy

Opção automática:

```bash
git tag v1.0.1
git push origin v1.0.1
```

O workflow `release.yml` publica a release e anexa `OpenCode Wallpaper.exe`.

Opção manual: criar uma release no GitHub com tag `v1.0.1` e anexar `OpenCode Wallpaper.exe` como asset.

## Público ou privado?

- **Público (recomendado):** as pessoas descarregam o exe diretamente e a atualização automática funciona sem autenticação — o exe consulta a API pública `api.github.com/repos/<repo>/releases/latest`.
- **Privado:** serve para guardar/distribuir manualmente, mas a atualização automática **não funciona** com a API sem token. Se quiser privado, hospede o exe numa URL pública (GitHub Release de outro repo público, raw, CDN, etc.) e eu ajusto o updater para essa URL.

Não há segredos nesta pasta: não contém `opencode.json`, tokens nem palavras-passe.

## Licenças

Os DLLs incluídos são o libwebp 1.4.0 oficial (BSD): ver `source/vendor/LICENSE-libwebp.txt` e `PATENTS-libwebp.txt`.

## Nota

O exe não é assinado digitalmente; o Windows SmartScreen pode avisar. Assinar com um certificado Code Signing remove o aviso.
