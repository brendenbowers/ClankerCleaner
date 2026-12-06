# ClankerCleaner carrier board

A 2-layer, 134 x 110 mm board that takes the Freenove ESP32-S3 WROOM dev board on two 1x20 sockets
(25.4 mm between the rows, antenna end toward the top edge, copper-free there). It carries:

- 12 V input (screw terminal `J1`, or a 5.5 x 2.1 mm barrel jack `J4`, centre pin positive; use one,
  not both) with PTC fuse, reverse-polarity Schottky and TVS, plus a 12 V to 5 V
  buck (AP63205) that powers the dev board's 5V pin through a Schottky, so USB and the buck can both
  be connected.
- Four powered outputs (pump, rinse, fill, dose), each with a relay, driver, LED and a two-pin
  terminal: pin 1 switched positive, pin 2 GND. The relay NC contact is unused. These replace the
  v1 COM/NO/NC terminals; do not use the old wiring diagram or old fabrication files.
- A separate load branch from the input: F2 (2 A hold PTC), D5 (reverse-polarity Schottky), D6 (TVS),
  C12 (100 uF, local energy for pump and valve starts).
  D31-D34 suppress the external loads at switch-off. F1 still protects the electronics/relay coils.
- Two 4-pin JST-XH sensor connectors that share 5 V and GND:
  - `J21` CLEAN TANK: 5V, LOW, HIGH, GND
  - `J22` DIRTY TANK: 5V, S1, S2 (optional), GND
- A jumper (`JP1` to `JP4`) per sensor input selects the sensor type: a shunt on pins 1-2 (`P`) enables
  the 15k pull-down for a PNP sensor, on pins 2-3 (`N`) enables a 100k pull-up for an NPN sensor.
  Put the shunts on the clean tank inputs for PNP and the dirty tank inputs for NPN, or swap them if
  your sensors differ. You need four 2.54 mm jumper shunts (LCSC C5305); they aren't on the BOM.
- An optional bare-probe leak input (`J30`) with a comparator and a trimmer (`RV1`) for sensitivity.
  R62 is 47k (1%), limiting the nominal reference to 0-2.24 V on a 3.3 V supply. The reference
  remains below the LMV331's VCC-0.7 V input ceiling with the trimmer's +/-20% resistance tolerance
  and input-bias allowance. The dry probe can reach VCC; TI specifies the correct low output when
  IN- is above common mode and IN+ remains inside it. Hysteresis and firmware support are deferred.

- A 2x8 expansion header (`J5`, bottom right) with ten spare GPIOs plus 3V3, 5V and GND. Each pin is
  named on the silkscreen.

## Expansion header notes

`J5` carries GPIO2, 4, 5, 6, 7, 8, 9, 10, 17 and 18. GPIO2 and 4 to 10 have ADC1, the ADC that still
works while Wi-Fi runs, and GPIO17/18 are UART1's default pins.

The other spare pins are left off on purpose: the strapping pins (0, 3, 45, 46), EN, USB (19, 20), the
serial console (43, 44) and GPIO48 (RGB LED) can stop the board booting or disturb those functions,
and GPIO35 to 37 belong to the octal PSRAM. Fewer long tracks also keep the GND pour in better shape.

- GPIO4 to 10, 17 and 18 go to the dev board's camera connector, so they're free only with no camera.
- GPIO2 also drives the dev board's on-board LED.
- **5V** comes from the buck converter, so it shares that 2 A with the ESP32 and sensors.
  The 12 V adapter's 3 A total budget also applies; 2 A on 5 V is not spare capacity when loads run.

## Powered outputs (v2 prototype)

Use the user's Arkare B0G1YX9JCZ adapter, listed as 12 V DC, 3 A, centre positive. Use the
5.5 x 2.1 mm compatible tip and check the actual label/polarity before connecting. J4 is the barrel
input; J1 remains an alternative input, not an output or a second simultaneous supply.

| Terminal | Load | Preliminary current at 12 V |
|---|---|---|
| J11 PUMP | Gikfun R385, B09ZX4TFNG | about 0.5 A from advertised <6 W |
| J12 RINSE | DIGITEN valve, B016MP1HX0 | 0.4 A from 4.8 W |
| J13 FILL | DIGITEN valve, B016MP1HX0 | 0.4 A from 4.8 W |
| J14 DOSE | Kamoer NKP, B07GWJ78FN | allow 0.42 A from family 5 W spec |

Connect each load positive to terminal 1 and negative to terminal 2. All outputs share input GND
and are off with their relays de-energized. Output voltage is the input minus fuse, diode, contact
and wiring drops; it is not regulated to exactly 12 V. Reversing a plain motor only reverses it, but
a load with its own protection diode would short the output, so keep to this polarity. The adapter,
controller and all loads share 3 A maximum.

Order **1 oz copper**, 1.6 mm FR4. The load supply is at least 1.9 mm wide with 0.8 mm vias where it
changes layer, output branches are 1.5 mm, and a fixed 2.5 mm back-layer rail returns ground to the
barrel jack. `J1` and the ESP32's GND pin tie into that rail with 1.5 mm tracks. By IPC-2221 at a 10 C
rise, 1 oz copper carries about 3.7 A at 1.9 mm and 3.2 A at 1.5 mm, and one 0.8 mm via about 2.9 A,
against a 1.72 A load budget. Those are estimates, not a measured qualification. Don't switch to 2 oz
without rechecking: this board's thinnest tracks and via sizes are below JLCPCB's listed 2 oz limits.

The approximately 1.72 A load budget excludes motor startup/stall current and electronics. F2's
2 A hold rating is at 20 C and falls with temperature: check the Littelfuse derating curve against
the actual enclosure temperature. A PTC is not a precise current limiter or instant disconnect.
Before ordering production boards, test simultaneous startup with the intended adapter, output
voltage under load, ESP32 brownouts, diode/connector/trace temperatures, and fault protection.
Do not increase fuse ratings to cure a startup failure without rechecking the whole power path.

Manufacturer references: [Gikfun R385](https://gikfun.com/products/gikfun-dc-6v-12v-micro-self-priming-diaphragm-pump-r385-suitable-for-water-dispenser-cooler-small-pumping-projects),
[Kamoer NKP manual](https://m.media-amazon.com/images/I/81o9jakHMZL.pdf),
[DIGITEN valve](https://www.digiten.shop/products/digiten-dc-12v-1-4-inlet-feed-water-solenoid-valve-quick-connect-n-c-normally-closed),
[Littelfuse PTC data](https://www.littelfuse.com/~/media/electronics/datasheets/resettable_ptcs/littelfuse_ptc_1812l_datasheet.pdf.pdf).
The pressure-operated valve specifies a 0.02 MPa minimum; check the actual variant for gravity feed.

## GPIO map

| Function | GPIO | Dev board pin |
|---|---|---|
| Dirty tank sensor 1 (NPN) | 1 | right row, 3 |
| Clean tank high (PNP) | 42 | right row, 5 |
| Clean tank low (PNP) | 21 | right row, 17 |
| Dirty tank sensor 2 (NPN, optional) | 14 | left row, 19 |
| Leak (HIGH = wet) | 47 | right row, 16 |
| Pump / rinse / fill / dose relay | 38 / 39 / 40 / 41 | right row, 9 / 8 / 7 / 6 |

The firmware (`src/Config/Config.ESP32.cpp`) already uses everything except GPIO14 and GPIO47. Those
two still need adding when the second dirty sensor and the leak sensor get firmware support.
Relays are active-high, so `RelayActiveLow = false`. The 1k gate pull-downs (R21-R24) keep them off
while the ESP32 boots or resets, even with pull-ups as strong as 4.7k on the pins. GPIO38-40 also go to
the dev board's SD slot, whose pull-ups Freenove doesn't document, so the pull-downs don't rely on them
being absent. A sensor input with nothing connected reads "dry".

## Files

| File | What it is |
|---|---|
| `design.py` | The circuit: every part, footprint and net. Edit this to change the design. |
| `placement.py` | Where each footprint sits on the board. |
| `make_schematic.py` | Writes `ClankerCleaner.kicad_sch` from `design.py` (labels, not wires). |
| `make_pcb.py` | Writes `ClankerCleaner.kicad_pcb`: placement, outline, GND pours, silkscreen labels. |
| `route.py` | Autoroutes with Freerouting, adds stitching vias, refills the pours. |
| `make_fab.py` | Builds `fab/` (Gerber zip, BOM, placement) for JLCPCB. |
| `make_pcbway.py` | Builds `fab/pcbway/` (BOM with manufacturer part numbers, SMD centroid with KiCad rotations) for PCBWay. Use the same Gerber zip, but never `fab/cpl.csv`. Order 4/4 mil there: the thinnest track is 0.125 mm. |

Rebuild from scratch (KiCad 10 installed with `winget install KiCad.KiCad`):

```
set PY=%LOCALAPPDATA%\Programs\KiCad\10.0\bin\python.exe
%PY% -I hardware\make_schematic.py
%PY% -I hardware\make_pcb.py
%PY% -I hardware\route.py
%PY% -I hardware\make_fab.py
```

`make_pcb.py` throws away any routing, so always run `route.py` after it. Freerouting leaves a few
low-current GND pads for the pour to connect, and which ones varies by run. That's fine as long as DRC
shows nothing unconnected; the fixed rail and ties in `make_pcb.py` carry the real current. Check with
`kicad-cli sch erc` and `kicad-cli pcb drc --refill-zones --schematic-parity`.
Run KiCad's Python on `hardware/check_powered_outputs.py` to verify the four output pinouts,
load protection polarity, leak-reference tolerance budget, footprint metadata, and PCB pad nets.
After value/metadata-only edits, run `make_schematic.py` then `make_pcb.py --sync` to preserve routing.
For silkscreen-only updates, run `make_pcb.py --silkscreen`, then DRC and `make_fab.py`.
Silkscreen uses at least 1 mm text height, 0.15 mm strokes, and 0.15 mm clearance.
Named nets use global labels; the PCB generator imports KiCad's unused-pin net names and keeps
full footprint identifiers, LCSC fields, and mounting-hole BOM exclusions consistent.

`route.py` needs, in the git-ignored `.cache/freerouting/`: `freerouting-2.5.0.jar` (from the
freerouting/freerouting GitHub release) and a Java 25 JRE unpacked to `jre25/` (Temurin 25).

## Parts

All BOM lines have LCSC part numbers (`LCSC` table at the end of `design.py`, looked up in
JLCPCB's parts library on 2026-11-03). Most passives, the AO3400A, the Schottky and signal diodes are
"basic" parts; the rest are extended and cost a small per-part fee at assembly. Stock changes, so
recheck when ordering. Notes:

- Q1-Q4 use **AOS AO3400A, JLCPCB C20917**, checked on 2026-11-04 as a Basic part supporting
  Economic and Standard SMT assembly. SOT-23 pins are 1 gate, 2 source, 3 drain, matching this PCB.
  Its maximum RDS(on) is 48 milliohms at VGS=2.5 V (25 C datasheet condition), suitable for the
  ESP32's 3.3 V control. The relay coils still run from the protected 12 V rail; no 5 V level shifter
  is required. D11-D14 retain coil flyback protection. The MOSFET is rated 30 V drain-source and
  +/-12 V gate-source; the SMBJ15CA rail clamp is specified at 24.4 V at its rated pulse current.
  This is a datasheet margin check, not a measurement of layout-induced ringing; scope drain
  transients on the prototype. Do not substitute an arbitrary "3400" without checking its datasheet.
  [JLCPCB listing](https://jlcpcb.com/partdetail/Alpha_OmegaSemicon-AO3400A/C20917),
  [AOS datasheet](https://www.aosmd.com/res/data_sheets/AO3400A.pdf).

- The 4.7 uH inductor (`L1`, Bourns SRN6045TA-4R7M, C2044594) had low stock when picked. A drop-in
  alternative is CENKER CKCS6045-4.7uH/M (C5291878); check its land pattern first.
- The LMV331 pinout (IN+ = 1, GND = 2, IN- = 3, OUT = 4, V+ = 5) was checked against the TI datasheet
  for the TI LMV331IDBVR (C34731). Other manufacturers' LMV331 can differ.
- The relays, screw terminals, barrel jack, sockets and headers are through-hole. `fab/cpl.csv` includes
  them, at the centre of each part, so JLCPCB can fit them. Check them in the placement preview.
- `make_fab.py` corrects rotations for LCSC footprints drawn differently from KiCad's (`JLC_ROTATION`).
  If you change a part number, check its rotation again. `fab/polarity-check.png` shows how each
  polarized part should sit in the preview.

## Before you order

1. **Check the dev board's row spacing** with calipers. The board assumes 25.4 mm centre to centre.
2. Check the relay pinout and footprint against the datasheet of the relay you order
   (the KiCad `SANYOU_SRD_Form_C` footprint is used: pin 1 COM, 3 NO, 4 NC, coil 2 and 5).
3. Complete the powered-output prototype tests above; F1 is 1.5 A hold for electronics and F2 is
   2 A hold for the loads. Neither value establishes a guaranteed safe motor stall current.
4. Open the board in KiCad and look it over: DRC passes, but only a person can judge the layout.
