# Arquitetura do cliente Xbox

O cliente Xbox entra em uma Play Room já criada pelo PS5Upload. Ele não fala o protocolo de
Remote Play da Sony, não recebe credenciais PSN e não substitui o host PS5Upload que está com o
jogo aberto.

```mermaid
flowchart LR
    P["PS5Upload no PS5"] -->|"vídeo, áudio e haptics"| X["PS5Upload Play Xbox"]
    X -->|"controle Xbox"| P
    H["Hub Play Room"] -. "convite e sinalização" .- X
```

## Caminho de dados

| Parte | Escolha do port | Referência técnica |
| --- | --- | --- |
| Convite e sala | Reutilizar o protocolo de `apps/play`: código, lobby, knock selado, reconexão e canal WebRTC. | Cliente PS5Upload Play existente. |
| Vídeo | H.264 e HEVC em baixa latência, fila curta de frames e pedido de keyframe após perda. | Arquitetura Sunshine/Moonlight. |
| Áudio | Opus com buffer de jitter pequeno e vídeo como relógio mestre. | Caminho de áudio de Play Rooms. |
| Controle | `Windows.Gaming.Input` → `play::proto::PadState` → canal da sala. | Moonlight Xbox e ProsperoSunshine. |
| Vibração | Mensagem de haptics da sala → motores esquerdo/direito do Xbox. | Moonlight Xbox. |

## Regras que o cliente deve preservar

- Um jogador convidado não recebe PS ou Create depois de entrar na partida. Isso protege o menu
  do PS5 do anfitrião.
- `View + Menu` é tratado localmente como o atalho de PS durante a escolha de usuário; a combinação
  não é transmitida ao jogo.
- Ao perder foco, desconectar ou abrir um menu do aplicativo, o cliente envia um estado neutro de
  controle uma vez. Nenhum botão pode ficar travado no PS5.
- A imagem só aparece após um frame-chave válido; frames atrasados são descartados, nunca exibidos
  depois de uma cena mais nova.
- O hub somente ajuda os aparelhos a se encontrarem. Mídia, voz e controles continuam diretamente
  entre host e convidado quando a rede permitir.

## Sequência de implementação

1. Adaptar o `Guest` e o transporte WebRTC existentes para WinRT, preservando os testes de
   `apps/play`.
2. Criar um `GuestSinks` Xbox: Media Foundation para H.264/HEVC e WASAPI/XAudio para Opus.
3. Ligar `GamepadAdapter` à sessão e confirmar controle, botão PS e vibração em um Series S.
4. Construir a interface de TV: código de seis caracteres, QR de convite, Jogar/Assistir, status
   de sinal e saída segura.
5. Empacotar como MSIX para instalar pelo Device Portal do Xbox em Developer Mode.

## Referências adotadas

ProsperoSunshine demonstra no PS5 o modelo que queremos manter: vídeo e áudio separados da
injeção de um controle virtual por jogador, co-op remoto e bloqueio de PS/Create para convidados.
Moonlight Xbox confirma que UWP em Xbox consegue vídeo, áudio, entrada e rumble em uma experiência
de TV. Estas referências orientam a arquitetura; este fork não copia seus binários nem seus
protocolos Moonlight/GameStream.
