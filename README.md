# OpenCode Wallpaper — release repo

Este repositório serve para distribuir **um único executável** que instala o fundo do OpenCode e se atualiza sozinho.

## Ficheiros

- `TrocarFundo.exe` — o executável único (o que as pessoas descarregam); **fica sempre onde foi descarregado**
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

2. Recompile:

   ```bat
   cd source
   build-single.bat
   ```

3. Copie `source\TrocarFundo-Single.exe` para a raiz como `TrocarFundo.exe`.

4. Faça commit e push.

## Como usar

1. Descarregar **apenas `TrocarFundo.exe`** e executá-lo (ele fica onde foi descarregado).
2. Escolher a imagem, clicar em **Aplicar fundo**.
3. O exe mostra apenas uma confirmação: **Fundo alterado com sucesso**. Não é preciso reiniciar — o OpenCode aplica a imagem sozinho em segundos.

## Funções da app

- Pré-visualização em tempo real com simulação da interface do OpenCode
- Modos de enquadramento: PREENCHER / AJUSTAR / ESTICAR
- Escurecimento da imagem e tema claro/escuro (segue o Windows)
- Notificações ricas com ícone, título, mensagem e barra de tempo
- Ícone na bandeja com menu e histórico de imagens recentes
- Histórico das últimas 8 imagens (`wallpaper-history.txt`) + atalho `H`
- **Slideshow**: troca automática a cada 10 s (botão *SLIDESHOW* ou tecla `S`)
- **Animações**: ficheiros GIF / WebP animados são usados tal qual e rodam como fundo

## Como funciona a atualização

No arranque, o exe consulta:

```
https://api.github.com/repos/<UPDATE_REPO>/releases/latest
```

Se `tag_name` for mais recente que `1.0.0`, procura o asset chamado `TrocarFundo.exe`, descarrega-o, renomeia o exe atual para `.old`, coloca o novo no lugar e reinicia. O `.old` é apagado no arranque seguinte. O utilizador **não reinstala nada**.

## Fazer deploy

Opção automática:

```bash
git tag v1.0.1
git push origin v1.0.1
```

O workflow `release.yml` publica a release e anexa `TrocarFundo.exe`.

Opção manual: criar uma release no GitHub com tag `v1.0.1` e anexar `TrocarFundo.exe` como asset.

## Público ou privado?

- **Público (recomendado):** as pessoas descarregam o exe diretamente e a atualização automática funciona sem autenticação — o exe consulta a API pública `api.github.com/repos/<repo>/releases/latest`.
- **Privado:** serve para guardar/distribuir manualmente, mas a atualização automática **não funciona** com a API sem token. Se quiser privado, hospede o exe numa URL pública (GitHub Release de outro repo público, raw, CDN, etc.) e eu ajusto o updater para essa URL.

Não há segredos nesta pasta: não contém `opencode.json`, tokens nem palavras-passe.

## Licenças

Os DLLs incluídos são o libwebp 1.4.0 oficial (BSD): ver `source/vendor/LICENSE-libwebp.txt` e `PATENTS-libwebp.txt`.

## Nota

O exe não é assinado digitalmente; o Windows SmartScreen pode avisar. Assinar com um certificado Code Signing remove o aviso.
