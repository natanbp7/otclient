# Branch `obliviat-15`

O motor do cliente da versão 15: o OTClient da tag `4.2` (commit `4955a3fa`), compilado
para Windows x64, macOS arm64 e Linux x64.

- só o motor mora aqui: fonte do OTClient, o patch de build e o workflow. Nenhum conteúdo
  do jogo passa por este repositório;
- o workflow é `.github/workflows/obliviat-15.yml` e roda a cada push neste branch. Com
  `[so:windows]`, `[so:mac]` ou `[so:linux]` na mensagem do commit, só aquele sistema roda.
  Os workflows do upstream foram tirados daqui para que nenhum deles rode neste fork;
- cada sistema publica numa release própria, trocada a cada build: `motor-15-windows`
  (`Obliviat-windows-x64.zip`, com o `Obliviat.exe`, e os símbolos à parte),
  `motor-15-mac` (`OTClient-mac-arm64.zip`, o mesmo contrato da `motor-mac`) e
  `motor-15-linux` (`OTClient-linux-x64.tar.gz`). A release `motor-mac` é do branch
  `obliviat-mac` e não é tocada aqui;
- o motor compilado fica em cache e só se recompila quando `src/`, `cmake/`,
  `overlay-ports/`, o `vcpkg.json` ou os presets mudam. As bibliotecas do vcpkg ficam
  numa pasta guardada pelo `actions/cache`, salva mesmo quando o build falha.
- **as três releases foram criadas à mão, uma vez** (`gh release create` com o login de
  quem é dono do fork). O token do workflow envia arquivo para uma release que já
  existe, mas não consegue CRIAR a release daqui: a tag nasceria num commit cujos
  workflows diferem dos do branch padrão, e o GitHub responde `403 Resource not
  accessible by integration`. Release apagada tem de ser recriada à mão antes do
  próximo build.

## O que muda em relação à tag 4.2

| arquivo | o quê |
| --- | --- |
| `src/CMakeLists.txt` | no Windows, o build `RelWithDebInfo` (o do preset `windows-release`) sai com subsistema de janela, sem console |
| `cmake/icon/otcicon.ico` | o ícone do executável de Windows |
| `obliviat/triplets/arm64-osx-13.cmake` | as bibliotecas do vcpkg com alvo macOS 13 (o jogo sai com alvo 13.3) |
| `src/framework/core/minizip/crypt.c` | na glibc anterior à 2.36 (a do build de Linux é a 2.34) não existe `arc4random_buf`: ali o sorteio lê o `/dev/urandom`. Windows, macOS e glibc nova seguem como eram |
| `src/framework/sound/` (`declarations.h`, `streamsoundsource.cpp`, `soundsource.cpp`, `soundbuffer.cpp`, `soundeffect.cpp`) | máquina **sem aparelho de som**: sem contexto de áudio o OpenAL não escreve nas variáveis de saída e o `alGetString` devolve nulo. O `StreamSoundSource::queueBuffers` lia o `queued` sem valor e, conforme o build, enfileirava mesmo assim; cada chamada falhava e o aviso de erro formatava o ponteiro nulo, o que faz o `fmt` lançar `format_error`. Agora a fila não roda sem contexto, as variáveis nascem com valor e o texto do erro nunca é nulo (`alErrorText`) |
| `src/framework/core/graphicalapplication.cpp` | o laço de eventos (a tarefa do `submit_task` que chama o `poll()`) registra a exceção que escapar e segue. Antes ela ficava guardada no `future` da tarefa, que ninguém lia: o laço morria calado, com a janela aberta e o laço de desenho rodando — sem timer, sem rede, sem Lua |

## O que cada sistema pede

- **Windows**: x64, nenhuma DLL além das do sistema (tudo estático);
- **macOS**: Apple Silicon, macOS 13.3 ou mais novo (o `minos` de todo Mach-O é conferido
  no build). O job roda em duas máquinas: a `macos-15` publica na release e a
  `macos-26` é reserva (só o artifact), porque a fila da `macos-15` pode ficar sem máquina;
- **Linux**: x64, compilado numa imagem de glibc 2.34 (`manylinux_2_34`) com o GCC 14 dela:
  Ubuntu 22.04+, Debian 12+, Fedora, Mint 21+, SteamOS. O build confere a glibc mais nova
  que o binário pede e o abre de verdade em quatro distros (AlmaLinux 9, Debian 12, Ubuntu
  22.04 e 24.04) com um X virtual. Do sistema ele usa o `libGL.so.1`, o `libX11.so.6` e,
  para o som, o `libasound.so.2` (sem ele, ou sem aparelho de som, o jogo abre mudo). A
  sonda confere também que um evento agendado dispara: um motor de pé com a janela aberta
  pode estar com o laço de eventos morto. Foi o que aconteceu em 23/12/2026 num teste com
  o conteúdo do jogo e sem aparelho de som (as duas últimas linhas da tabela acima), e a
  suspeita caiu por engano na glibc 2.28: a `manylinux_2_28` compila e abre nas sondas, e
  dá para voltar a ela se uma distro mais antiga importar (o cabeçalho do job diz como).
