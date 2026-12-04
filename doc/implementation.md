# Implementation Notes

Notes on implementing the protocol. Not part of the specification.



## Server Discovery Protocol

### Client: Seeking
Create a UDP socket with `SO_BROADCAST` and send the seek without binding a port, the OS assigns an ephemeral one.
Receive the infos on the same socket until a timeout (e.g. 1s) expires.

### Client: Firewalls
Stateful firewalls (e.g. Linux conntrack) may drop the replies to a broadcast seek, as they come from an address the
seek wasn't sent to. Listening for the periodic broadcasts on `PHYOIP_DISCOP_DEFAULT_CLIPORT` works around this.

Multiple clients on the same host listening on `PHYOIP_DISCOP_DEFAULT_CLIPORT` need `SO_REUSEADDR`.

### Server: Multiple Network Interfaces
A broadcast to `255.255.255.255` is usually sent on one interface only. Send the periodic broadcast to the directed
broadcast address of each interface instead (e.g. `192.168.1.255`).

If a seek is sent to an address of another interface than the one leading to the client, the reply might have a
different source address. `IP_PKTINFO` allows to reply from the address the seek was sent to.

### Server: Private Address Check
Seeks can have a spoofed source address, so a server reachable from the internet can be abused for reflection
attacks. Answer only seeks from private and link-local addresses:
- `10.0.0.0/8`
- `172.16.0.0/12`
- `192.168.0.0/16`
- `169.254.0.0/16`

### Server: Rate Limiting
Limit the replies per source address.

### Server: Privacy
The peer info is visible to everyone on the network. Consider an option to disable discovery.
