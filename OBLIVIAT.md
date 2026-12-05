# Branch `obliviat-mac`

Build do cliente do Obliviat para macOS (Apple Silicon).

- o motor é o OTClient do commit `99d43bd65`, o mesmo que gerou o cliente de Windows;
- o conteúdo vem do zip público de download do cliente e vai em
  `Obliviat.app/Contents/Resources/cliente`;
- o executável principal é `obliviat/abrir.c`: na primeira abertura ele copia o conteúdo
  para `~/Library/Application Support/Obliviat/cliente` e abre o OTClient de lá, para o
  updater gravar numa pasta comum sem mexer no app assinado;
- o workflow é `.github/workflows/obliviat-mac.yml`, e roda a cada push neste branch ou
  por `workflow_dispatch`. O motor compilado fica em cache e só se recompila quando
  `src/`, `cmake/` ou o `vcpkg.json` mudam. Os outros workflows do upstream foram tirados
  daqui para que nenhum deles rode neste fork;
- o app sai assinado só ad-hoc: na primeira abertura o macOS pede liberação manual.
- cada build também publica o motor sozinho (`OTClient.app`, sem conteúdo) na release
  `motor-mac`, de onde o Obliviat Launcher para Mac o tira para levar dentro dele. A
  release não expira, ao contrário do artifact (14 dias) e do cache (7 dias sem uso).
