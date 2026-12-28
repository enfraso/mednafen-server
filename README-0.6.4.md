# Mednafen Server Web Admin 0.6.4

Continuação da versão 0.6.3 (Dual Stack).

## UPnP

Adiciona mapeamento automático da porta TCP do servidor via UPnP IGD (WANIPConnection ou WANPPPConnection), sem dependência de biblioteca externa. O recurso é executado em thread separada e não bloqueia o servidor.

Configuração:

```ini
port 4046
upnp 1
```

- `upnp 0`: desativado (padrão quando ausente).
- `upnp 1`: habilitado.
- Mapeia somente TCP, na porta configurada.
- Solicita concessão permanente (`NewLeaseDuration=0`).
- Não remove o mapeamento ao encerrar o servidor.
- Revalida a cada 30 minutos após sucesso e tenta novamente a cada 5 minutos após falha.
- O servidor continua funcionando se o roteador não suportar UPnP.
- Mensagens de sucesso ou falha aparecem no console.
- UPnP abre acesso externo no roteador. Use apenas em rede confiável.

## Dual Stack

Mantém listeners independentes IPv4 e IPv6 e as correções de banimento da versão anterior. UPnP IGD mapeia apenas IPv4; IPv6 depende de endereço público e firewall.

## Compilação

Linux: `./configure && make -j2`

Windows/Cygwin: `./build-windows-cygwin.sh`

O executável Linux x86_64 está em `src/mednafen-server-linux-x86_64`. A versão Windows não foi compilada neste ambiente.

## Validação

Compilação Linux bem-sucedida. Inicialização com UPnP habilitado e indisponível testada: servidor permanece ativo e agenda nova tentativa. Mapeamento real em roteador UPnP não foi validado neste ambiente.
