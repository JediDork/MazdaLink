# Protocol research

All candidates are unvalidated on target hardware.

| Candidate | Evidence needed |
|---|---|
| FEN | Factory code timing, polarity, code tables by ECU |
| MEN | Electrical characteristics, meaning of monitoring signal |
| KLN | Physical layer, initialization, packet framing, sensor definitions |
| ISO 9141 / KWP2000 | Verify applicability to specific ECU |
| J1850 PWM | Verify applicability; separate physical interface required |

Research leads (not verified specifications):
- https://github.com/Battlecake91/Mazda_626_ECU_ReverseEngineering
- https://github.com/muki01/OBD2_KLine_Library
- https://forum.forscan.org/viewtopic.php?p=5

Detection must remain passive by default. Active probes require explicit stationary test mode, documented read-only requests and a verified physical layer. Never infer protocol solely from voltage or a single response.
