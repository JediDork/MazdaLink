# ESP32 prototype — bench design, not vehicle-approved
Target ESP32-WROOM-32 DevKit (38-pin). Verify actual board labels. UART2 RX16/TX17, FEN25, TEN26, MEN27, RPM32, TX enable33. No vehicle outputs enabled in firmware.

## Bench wiring
USB powers ESP32; no boat supply attached. Use a 10k potentiometer between 3.3V and GND with wiper to GPIO34 for analogue experiments. For logic simulation use internal software only. Do not attach ECU until interfaces are verified.

## Proposed vehicle interface
K-line: automotive transceiver such as L9637D, with logic interface selected against manufacturer datasheet; default-disabled TX gate independent of boot. FEN/MEN: protected high-impedance sensing, polarity and voltage measured before selecting pullups and optocoupler resistors. TEN: manual grounded diagnostic switch only after pin identification, engine stopped; no software actuation in first prototype. RPM: dedicated automotive ignition pulse conditioner, not direct GPIO or generic optocoupler. Power: fused automotive transient-protected 12V-to-5V converter; common ground topology verified before connection.

## Purchase now
ESP32 DevKit, breadboard, jumper leads, 10k potentiometer, resistor assortment, multimeter or logic analyser for conditioned 3.3V signals. Optional L9637D samples and SOIC adapter for bench evaluation. Do not buy final vehicle interface or connector until ECU pin labels and electrical measurements are known.

## Open design gates
Confirm ECU connector populated pins, voltage/polarity, K-line transceiver datasheet logic thresholds and application circuit, automotive transient protection, input loading, fail-safe TX gating. No final vehicle schematic can be certified from unknown ECU electrical characteristics.
