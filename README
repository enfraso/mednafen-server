# Mednafen Server Web Admin 0.6.4

Servidor de netplay baseado no Mednafen Server 0.5.2, com painel web administrativo, gerenciamento de salas, suporte simultâneo a IPv4 e IPv6 e mapeamento opcional de porta via UPnP IGD.

A versão do projeto é **0.6.4**. O histórico original do servidor está preservado no arquivo `ChangeLog`; as funcionalidades desta distribuição estão documentadas em `README-WEB-ADMIN.md`.

## Principais recursos

- Protocolo de netplay do Mednafen mantido.
- Painel administrativo HTTP local com autenticação por Bearer Token.
- Listagem de salas e jogadores; kick, banimento, bloqueio de entrada e administração de salas.
- Transferência da propriedade administrativa de salas e administração delegada pelo chat.
- Listeners IPv4 e IPv6 independentes na mesma porta TCP, por padrão 4046.
- Normalização de endereços IPv4/IPv6 para banimento e desbanimento.
- UPnP IGD opcional para mapeamento TCP IPv4 no roteador.

## Compilação

Linux:

```sh
./configure
make -j2
```

Windows com Cygwin (não é uma compilação MinGW nativa):

```sh
./build-windows-cygwin.sh
```

O executável Windows exige o runtime Cygwin e as DLLs indicadas por `cygcheck`. A versão Windows não foi compilada nem testada nesta entrega.

## Configuração e execução

O pacote contém dois arquivos `standard.conf`. O arquivo `src/standard.conf` inclui explicitamente `upnp 1` e deixa o painel comentado; o arquivo da raiz habilita o painel com um token de exemplo e não declara `upnp`. Escolha o arquivo de configuração explicitamente ao executar e defina um token longo e aleatório antes de habilitar o painel.

Exemplo no diretório raiz:

```sh
./src/mednafen-server ./standard.conf
```

Para habilitar UPnP, adicione ao arquivo efetivamente usado:

```ini
port 4046
upnp 1
```

Para habilitar o painel local:

```ini
adminwebport 8766
adminwebtoken SUBSTITUA_POR_UM_TOKEN_LONGO_E_ALEATORIO
```

Acesse `http://127.0.0.1:8766/`. O painel não deve ser exposto diretamente à Internet. Os arquivos `web/index.html`, `admin-bans.txt` e `admin-audit.log` são resolvidos a partir do diretório de trabalho.

## UPnP e conectividade

O servidor solicita um mapeamento permanente (`NewLeaseDuration=0`) para a porta TCP configurada, tenta novamente a cada cinco minutos após falha e revalida a cada 30 minutos após sucesso. Não solicita a remoção do mapeamento ao encerrar. UPnP não garante acesso externo: depende do roteador, da topologia da rede e de eventuais firewalls. IPv6 não é aberto por UPnP nesta implementação. Não há mapeamento UDP.

## Estado de validação

A compilação Linux e a inicialização com UPnP indisponível foram reportadas como bem-sucedidas. O mapeamento em roteador real e a compilação/execução Windows permanecem pendentes. Consulte `README-0.6.4.md` e `DUALSTACK-TESTS.txt` para os detalhes da entrega.

## Documentação

- `README-WEB-ADMIN.md`: recursos, configuração, API e limitações.
- `README-0.6.4.md`: notas específicas de Dual Stack e UPnP.
- `ChangeLog`: histórico das alterações.
- `COPYING`: licença original GPL.

Servidor baseado no Mednafen Server; autoria e licença originais preservadas.
