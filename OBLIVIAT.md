# Branch `obliviat-mac`

Build do cliente do Obliviat para macOS (Apple Silicon).

- o motor é o OTClient do commit `99d43bd65`, o mesmo que gerou o cliente de Windows;
- o conteúdo vem do zip público de download do cliente;
- o workflow é `.github/workflows/obliviat-mac.yml`, e roda a cada push neste branch ou
  por `workflow_dispatch`. Os outros workflows do upstream foram tirados daqui para que
  nenhum deles rode neste fork;
- o app sai assinado só ad-hoc: na primeira abertura o macOS pede liberação manual.
