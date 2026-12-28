# Mednafen Server Web Admin — Extended build

Base: Mednafen-Server 0.5.2. The original GPL license is retained in `COPYING`.

## Implemented

- Room creator is tracked by unique connection session ID, independent of controller/player number.
- Non-admin players are rejected server-side when attempting controller swap and emulator control commands below `0x40` (including reset/F10). The creator is always an administrator; the creator can grant multiple additional administrators using in-game chat commands.
- Local web panel with bearer-token authentication, bound to `127.0.0.1` only.
- Live room/player list including client ID, nickname, IP, controller mask and creator marker.
- Administrator actions: reset, controller swap, kick a connected client, ban an IPv4/IPv6 address, unban an address, globally block/reopen new server connections, lock/unlock new joins in a room, set a room's player limit (1–32), and close a room.
- IP bans persist in `admin-bans.txt` in the server working directory.
- Administrative actions are appended to `admin-audit.log`; the latest 500 actions are available from `/api/audit` while the process is running.
- Status reports accepted and rejected connection counters.

## Not implemented / limitations

The following items from the feature wishlist are not implemented in this build: owner-authorized kick from the web panel, temporary bans/expiry, whitelist, per-IP connection-rate limiting, persistent multi-admin accounts/roles across server restarts, room passwords/private-room admission, actual game-state freeze, CPU/RAM/bandwidth telemetry, scheduled restarts, configuration backups, Discord integration, and external notification delivery. Room-owner privileges currently apply to protocol-level reset/swap enforcement; kick and other moderation endpoints require the global administrator bearer token. Do not treat a UI control as a security boundary: authorization is enforced by the server.

The server protocol does not expose a stable authenticated user identity. IP bans can affect multiple users behind NAT and can be bypassed by a changed IP. IPv4 and IPv6 are supported as literal addresses.

## Build

Linux:

```sh
./configure
make -j"$(nproc)"
```

Windows (Cygwin build, not native MinGW):

```sh
./configure
make -j2
```

The Windows executable requires the Cygwin runtime and the dependent Cygwin DLLs. A native MinGW build is not claimed.

## Enable panel

In `standard.conf`:

```ini
adminwebport 8766
adminwebtoken REPLACE_WITH_A_LONG_RANDOM_SECRET
```

Run from the project directory so `web/index.html`, `admin-bans.txt`, and `admin-audit.log` resolve in the expected working directory. Open `http://127.0.0.1:8766/` and enter the token.

The listener binds to loopback only. For remote administration use an SSH tunnel or a properly secured reverse proxy with TLS and access controls; do not expose the plain HTTP listener directly to the Internet.

## API

All API routes require `Authorization: Bearer <admin-token>`.

- `GET /api/status`
- `GET /api/bans`
- `GET /api/audit`
- `POST /api/rooms/{id}/reset`
- `POST /api/rooms/{id}/swap?from={zero-based}&to={zero-based}`
- `POST /api/clients/{client-id}/kick`
- `POST /api/ban?ip={IPv4-or-IPv6}`
- `POST /api/unban?ip={IPv4-or-IPv6}`
- `POST /api/rooms/{id}/lock`
- `POST /api/rooms/{id}/unlock`
- `POST /api/rooms/{id}/maxplayers?value={1..32}`
- `POST /api/rooms/{id}/close`
- `POST /api/server/lock`
- `POST /api/server/unlock`

`client-id` is the server's client slot ID and can be reused after a disconnect; use it only with a fresh `/api/status` response.

## Validation

The Linux build completed successfully. HTTP smoke tests covered authenticated status, ban listing, IP ban persistence during runtime, unban, and audit endpoint availability. Full end-to-end testing with real Mednafen clients is still required for kick/close lifecycle, room locking, max-player behavior, reset/swap propagation, and client reconnect behavior. Windows compilation and runtime have not been validated in this environment.


## Transferência de propriedade da sala (0.6.1)

O administrador global pode transferir a propriedade administrativa de uma sala para qualquer jogador que esteja conectado nela. No painel, use **Transferir administração** no cartão do jogador escolhido. A transferência é imediata e registrada em `admin-audit.log`.

A propriedade é identificada pelo `session_id` exclusivo da conexão, não pelo número do jogador nem pelo controle atribuído. Após a transferência, o novo proprietário passa a ser autorizado pelo servidor a executar os comandos de reset e troca de controles; o proprietário anterior perde essa autorização, salvo se também possuir acesso administrativo global. O jogador escolhido precisa continuar conectado à mesma sala no momento da operação.

Endpoint: `POST /api/rooms/<room_id>/transfer?client_id=<client_id>` (requer o Bearer Token administrativo). O servidor valida que o cliente de destino pertence à sala indicada.

**Limitação de autorização:** nesta versão, a transferência é iniciada pelo painel administrativo global. O protocolo original do cliente Mednafen não oferece um comando de transferência de proprietário exposto pela interface do jogo. Permitir que o próprio criador faça a transferência diretamente pelo cliente exigiria estender também o cliente Mednafen ou implementar um mecanismo separado de autenticação por jogador; não se deve entregar o token administrativo global aos jogadores.


## Administração delegada por comando de chat (0.6.2)

O criador da sala pode conceder poderes administrativos a vários jogadores diretamente pelo chat do Mednafen, sem usar o painel web:

- `/admin 3` — concede administração ao jogador que atualmente controla o controle 3.
- `/admin 1` — concede administração ao jogador que atualmente controla o controle 1.
- `/unadmin 3` — revoga a administração delegada do jogador que atualmente controla o controle 3.

O número é o número do controle exibido ao jogador (base 1). O servidor localiza a conexão que possui esse controle naquele momento. Se o controle estiver duplicado por mais de uma conexão, o comando é recusado por segurança. O comando não aparece no chat público.

O criador pode conceder administração a vários jogadores. Todos os administradores delegados podem executar `/swap` e os comandos de controle do emulador, incluindo reset/F10, mesmo depois que o criador sair. Somente o criador original pode conceder ou revogar esses poderes; administradores delegados não podem promover outros jogadores. A autorização é vinculada ao identificador único da conexão, não ao slot ou ao controle, e termina quando aquela conexão se encerra.

A lista de administradores é mantida enquanto a sala existir, mas não é persistida após o encerramento da sala ou reinicialização do servidor.
