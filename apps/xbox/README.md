# PS5Upload Play Xbox

Cliente UWP para Xbox em Developer Mode que entra em uma Play Room do PS5Upload sem depender do
navegador Edge. Este diretório é o início do port; ele não substitui o Minion e não instala nem
modifica nada no PS5.

## O que já está no port

- núcleo portátil de entrada, compilado e testado no host;
- mapeamento Xbox → DualSense no mesmo `play::proto::PadState` usado por `apps/play`;
- atalho seguro `View + Menu` para o botão PS, sem deixar `Create + Options` escapar para o jogo;
- encaminhamento de rumble esquerdo/direito para os motores do Xbox;
- adaptador UWP com `Windows.Gaming.Input`, pronto para ser usado pela tela 10-foot do Xbox.

O primeiro commit não finge reproduzir mídia: a próxima etapa integra o cliente de Play Room já
existente em `apps/play/src/{core,net,app}` e, então, os decodificadores Media Foundation para
H.264/HEVC e Opus. O protocolo de sala, os convites e a conexão direta continuarão compatíveis
com o PS5Upload upstream.

## Estrutura

| Caminho | Responsabilidade |
| --- | --- |
| `include/` e `src/` | Código portátil de controle e vibração. |
| `tests/` | Testes de mapeamento executáveis fora do Xbox. |
| `uwp/` | Adaptadores específicos de UWP/Xbox; exigem Visual Studio no Windows. |
| `docs/ARCHITECTURE.md` | Fluxo de mídia, entrada e etapas do port. |

## Validar o núcleo

```sh
cmake -S apps/xbox -B build/xbox-core
cmake --build build/xbox-core
ctest --test-dir build/xbox-core --output-on-failure
```

## Próximos marcos

1. Tela UWP: código de sala, conexão, estado do convite e seleção Jogar/Assistir.
2. Transporte: reutilizar `apps/play/src/net` para convite, hub e canal de dados WebRTC.
3. Mídia: Media Foundation para vídeo H.264/HEVC, Opus para áudio e estatísticas de latência.
4. Sessão: assento de jogador, reconexão e retorno de vibração em hardware.
5. Empacotamento: MSIX para instalação via Xbox Device Portal em Developer Mode.

## Projeto UWP e pacote para Xbox

`uwp/PS5UploadPlayXbox/PS5UploadPlayXbox.vcxproj` contém a primeira tela 10-foot, a sessão
WebSocket direta (`/api/join/ws`), envio dos frames do controle e recepção de mídia. Em um PC com
Windows, Visual Studio 2022, a carga **Desenvolvimento para a Plataforma Universal do Windows** e
o SDK do Windows instalados, execute:

```powershell
pwsh apps/xbox/uwp/build-msix.ps1
```

O pacote aparecerá em `AppPackages/` e poderá ser instalado no Xbox pelo Device Portal. A sessão
de rede já funciona como base de integração; o decodificador Media Foundation e o áudio Opus ainda
precisam ser conectados antes de considerar o pacote jogável.

## Licença

Este fork permanece sob GPL-3.0-or-later. O código de Remote Play herdado pelo projeto tem as
obrigações AGPL-3.0 documentadas pelo repositório principal; qualquer distribuição do cliente
Xbox continuará publicando o código-fonte correspondente e os avisos de licença.
