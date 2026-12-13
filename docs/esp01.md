# ESP-01 prototype

Target assumes 1 MB flash; verify module before flashing. GPIO0/GPIO2 are boot straps and must be high at reset. UART TX emits boot messages: hardware must prevent these reaching the ECU. No vehicle GPIO enabled in firmware. Use regulated 3.3 V with adequate peak current, protected automotive supply and verified signal interfaces. Pin allocation is provisional. TEN must be manual or separately gated; never use a boot strap to drive it directly. ESP-01 has limited pins; simultaneous capture and serial may require external hardware or a larger board.
