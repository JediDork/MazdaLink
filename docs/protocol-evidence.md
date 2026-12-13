# Protocol evidence

Research date: 2026-12-14. No target ECU hardware validation yet.

## FEN
Snap-on Asian Import Vehicle Communication manual, figure 12-4:
https://www.scannerdanner.com/media/kunena/attachments/1222/AsianImportVehicleCommunicationSoftwareManual_EAZ0025B02H.pdf#page=113
Nominal logical long pulse 1200 ms, short 400 ms, digit separation 1600 ms, code separation 4000 ms. Verify polarity, exact gap timing and startup behavior against captures. TEN grounding is a stationary test operation, not a normal driving mode.
1994 626 workshop manual: https://www.manualslib.com/manual/1067219/Mazd-626-1994.html (pp 339-341; verify engine-specific code tables).

## KLN and MEN
https://forum.forscan.org/viewtopic.php?t=5 documents K-line wiring for EU 626 GE, 323 BA/BJ and later GF; early GF uses J1850 PWM. This is transport evidence, not proof of standard J1979 support.
https://mazda626ge.de/viewtopic.php?p=89058 reports MEN replaced by KLN around MY1996; market variations remain.
https://www.pmx626.info/EU/Mazda%20626%20%26%20MX-6/Workshop%20Manuals/PDF/1998%20EU%20Supplement_OCR.pdf#page=119 documents KLN live monitoring on a diesel variant, not KL-DE.
https://www.mazda626ge.de/viewtopic.php?p=90029 describes KL05 internal bus reverse engineering, not a working external serial protocol.
https://github.com/Battlecake91/Mazda_626_ECU_ReverseEngineering is a research lead; licensing and code not audited.

## Standard ISO 9141 candidate
https://netcult.ch/elmue/Hud%20Ecu%20Hacker/
5 baud address 33 hex, sync 55 hex, two keywords, complement second keyword, expect CC hex, then 10400 baud serial. This is a candidate only; do not automatically transmit on unknown electrical interfaces. KWP and Mazda-specific commands remain separate research items.

## Standard J1979 candidate
https://obd-data.com/pids/
Mode 01 PID 00 capability bitmap; 05 coolant A-40; 0C RPM (256*A+B)/4; 11 throttle A*100/255; 0E timing A/2-64; 0F intake temp A-40; 10 MAF (256*A+B)/100. Only enable after validated compatible response. Proprietary PID addresses unknown.

## Design decisions
Discover capabilities independently; FEN and serial may coexist. Unknown or silent lines are not evidence of no faults. Passive capture first; explicit stationary opt-in for documented read-only probes after physical layer verification. No actuator tests or writes. Use protected inputs and separate K-line transceiver; never attach raw vehicle signals to GPIO.

## Next validation
Obtain connector photo, populated pin labels, ECU label if possible, protected scope captures of FEN and MEN/KLN, and known-good scanner session if available. Verify timing against factory manual and capture. Record raw frames with direction and timestamps; compare sensor values against independent measurements. No unsupported live values displayed.
