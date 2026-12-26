# Hot Water Sensor

A battery sensor that straps to the outside of your geyser's hot water pipe. It tells you when the water is hot, and reminds you when the geyser may have been left on. You can print and build it yourself.

Nothing connects to the geyser's wiring, no water pipe is opened, and the geyser stays closed.

| The probe in its saddle, strapped to a pipe | The sensor, with the battery pack tipped out to charge |
|---|---|
| ![A printed saddle held to a pipe by two cable ties](docs/images/saddle.png) | ![The battery pack tipped out of the case](docs/images/pack_out.png) |

The case is 83 × 75 × 24 mm, and the saddle 66 × 24 × 16 mm. The probe's cable is not drawn.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes. Companies are welcome to take it further: see [To make this a product](#to-make-this-a-product).

## What it does

- **Says when the water is hot.** Two beeps, and the receiver shows it on its web page.
- **Reminds you of a forgotten geyser.** If the pipe stays hot for more than two hours, it beeps three times, again every ten minutes for the first hour, and the receiver shows a warning on its display and its web page. A message on your phone would have to be set up in Boodskap or in your LoRaWAN server.
- **Runs for a long time on one charge.** The battery pack snaps out and charges from any USB-C charger. [More below](#battery).
- **Uses the home receiver or LoRaWAN.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform, or to a LoRaWAN gateway. You can switch later without opening it.

```mermaid
flowchart LR
  P[Probe on the hot pipe] --> H[Hot water sensor]
  H --> Z[Its own beeper]
  H -- LoRa --> R[Home receiver]
  H -- LoRaWAN --> G[Gateway and network server]
  R -- home Wi-Fi --> S[Boodskap]
  G --> S
```

### What it can't know

- **It feels the pipe, not the water in the tank.** While no water flows, only the heat that creeps out along the metal warms the pipe. So the pipe is cooler than the tank and lags behind it, and how much depends on the geyser and the place. That is why you [set the limits for your own geyser](#setting-it-up).
- **It can't see the switch.** A full tank stays hot for hours after the geyser was switched off, and may keep the pipe warm too. `left_on` means "still hot, please check", and not "it is on".

> [!CAUTION]
> This is a convenience and not a safety device. It can't tell whether water is safe to touch or too hot, and it does not notice a faulty thermostat. Always test the water before a bath, above all for children and older people. Keep using the switch, the thermostat and the safety valve as the geyser's maker says.

## How it fits together

![Cutaway of the hot water sensor in use: the saddle presses the probe to the hot outlet pipe below the geyser, and the box hangs on the dry side of the bathroom wall](docs/images/cutaway.png)

The front of the box is cut away here, and so are the pipe and the saddle. The foam sleeve that goes over the saddle is left out, and distances are shortened.

![Exploded view of the hot water sensor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified.

## Parts and cost

About **₹2,680** for one sensor wired by hand, before delivery. The electronics' prices were on Indian shops' pages in December 2026, and those marked "est." are our estimates. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| DS18B20 steel probe, 1 m cable ([Robocraze](https://robocraze.com/products/ds18b20-waterproof-digital-thermometer-sensor-probe)). To reach out of the bathroom, take the one with [3 m](https://robocraze.com/products/ds18b20-digital-temperature-sensor-probe-with-3m-waterproof-cable-7semi) for ₹305 | 64 |
| Active buzzer board, 3.3 to 5 V ([Robocraze](https://robocraze.com/products/active-buzzer-module)) | 25 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| Resistor 4.7 kΩ | 2 (est.) |
| M2.5 × 8 mm screws: 3 pan head, 4 countersunk | 30 (est.) |
| Wall screws with plugs: 2 pan head 4 mm, 2 countersunk 3.5 mm | 30 (est.) |
| About 65 g of PETG or ASA for the case | 90 (est.) |
| About 21 g of polycarbonate (PC) for the saddle, at about ₹7,400 for a 1 kg spool ([Tanotis](https://www.tanotis.com/products/polymaker-1-75mm-polylite-pc-filament-1kg-transparent)). For a single saddle, a printing service costs less than a spool | 155 (est.) |
| 2 cable ties 4.8 × 200 mm, heat-stabilised nylon; EPDM foam strip 3 × 6 mm, as for sealing doors; 15 cm of foam pipe sleeve | 100 (est.) |
| Wire, heat-shrink tube, mounting tape, small cable ties, epoxy | 170 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

## Printing

> [!TIP]
> Measure the spring contacts, the charger board and the battery cell before you print. Their sellers do not state every size. If yours differ, change `contact_l` and `contact_w` in [`case.part.txt`](hardware/source/case.part.txt) and `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt). The pack is made for a cell of 50 × 34 × 10 mm and leaves about 2 mm above it, because these cells vary and swell a little with age. Do not press in a larger one.

Use 0.2 mm layers, and 4 walls for the case and the pack. **Print the saddle solid**, with 6 walls and 100% infill. Nothing needs supports, and the files already lie the right way up. The saddle stands on its closed end, so give it a brim.

| File in [`hardware/stl`](hardware/stl) | Copies | Material |
|---|---|---|
| `pipe_saddle.stl` | 1 | **Polycarbonate (PC)** only, and not a blend such as PC with PETG or ABS. It needs a printer with a hot nozzle and a closed chamber. See [why](#strength-of-the-saddle) |
| `case.stl`, `lid.stl` | 1 each | PETG or ASA |
| `pack_shell.stl`, `pack_cover.stl` | 1 each, and 1 more of each for a spare pack | PETG or ASA |

There is one print plate for each material, [`plate_1_petg_case.3mf`](hardware/plate_1_petg_case.3mf) and [`plate_2_pc_saddle.3mf`](hardware/plate_2_pc_saddle.3mf). [`hot_water_sensor.step`](hardware/hot_water_sensor.step) is for changing the parts in a CAD program.

The saddle is drawn for pipes of 15 to 28 mm outside diameter. That covers the usual ½ and ¾ inch pipes.

### Strength of the saddle

The ties pull on the saddle day and night, and the pipe is hot. Heat and a lasting pull together weaken plastic far more than either alone. Our first saddle, in ASA with a flat back, failed this check with a factor of only 0.2 to 0.3. So the saddle is now thicker, has a round back that spreads the pull, and is made of polycarbonate.

These are computer simulations and not tests of a real part. A factor of 1 is the limit, and we aim for at least 2. The pull is our assumption: 50 N, about 5 kg, in each tie.

| Case | Pipe | Heat and time | Factor | Bends by |
|---|---|---|---|---|
| Ties stay tight | 15 mm | 75 °C for ten years | 3.2 | 0.09 mm |
| Ties stay tight | 21 mm | 75 °C for ten years | 7.4 | 0.03 mm |
| Ties stay tight | 28 mm | 75 °C for ten years | 7.4 | 0.01 mm |
| Thermostat fails | 15 mm | 95 °C for 8 hours | 5.0 | 0.07 mm |

The foam is squeezed by about 1 mm, so bending this little should not take the probe off the pipe. The program had no measurements of polycarbonate this hot for this long and extrapolated them. In its worst case about half of these factors are left, which is below our aim for the 15 mm pipe. It does not cover steam, chemicals or a bad print. The same shape in ASA only reached 0.5 to 1, so do not swap the plastic.

### Strength of the battery pack's latch

Also simulated and not tested on a print: PETG at 40 °C, with the same aim of at least 2. The weakest place we checked has a factor of about 2.3 when the pack is pulled with 20 N, about 2 kg, and 3.0 when a thumb presses the latch. A 20 N pull on the lid gives 8, with the case on all four wall screws. With only the two behind the pack, the floor can crack. A poor print can break at such a pull, so press the latch to take the pack out and do not tear at it. Falls and wear are not covered.

## Wiring

**Cut one pin first.** By Seeed's own board files, the radio board has a 10 kΩ resistor from D0 to 3V3 and a small button from D0 to GND. The probe also works with them, but pressing that button cuts off its reading.

1. Before you join the two boards, cut the XIAO's D0 pin flush with its black strip, so that it can't enter the radio board. D0 is the first pin on the left with the USB socket at the top. If the strip isn't soldered yet, pull that one pin out of it instead.
2. Join the boards. Then check with a meter, with no battery, no USB and nothing else on D0: it must not show about 10 kΩ between D0 and 3V3.
3. Solder the wires for D0 to the XIAO itself. With the 4.7 kΩ resistor in place, the meter then shows about 4.7 kΩ.

![Wiring diagram with every part named, and the D0 pin marked as cut](docs/images/wiring.png)

| From | To |
|---|---|
| Battery pack +, − | XIAO BAT+, BAT− pads |
| Probe, red | 3V3 |
| Probe, black | GND |
| Probe, yellow | D0, on the XIAO itself |
| 4.7 kΩ resistor | Between D0 and 3V3 |
| Buzzer board VCC, GND | 3V3, GND |
| Buzzer board I/O | D6 |

The radio board uses D1 to D5 and D8 to D10, so leave those free. D7 is free too. The BAT pads are under the XIAO: solder that lead before you join the boards.

## Circuit board

The pictures of the board are [at the top of this page](#hot-water-sensor).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. No pin has to be cut either, because D0 is not joined to the radio board here.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/hot_water_sensor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

| File in [`hardware/pcb`](hardware/pcb) | What it is for |
|---|---|
| [`hot_water_sensor_gerbers.zip`](hardware/pcb/fabrication/hot_water_sensor_gerbers.zip) | For the board maker: 2 layers, 1.6 mm thick, lead-free finish |
| [`…_parts_list.csv`](hardware/pcb/fabrication/hot_water_sensor_parts_list.csv), [`…_placement.csv`](hardware/pcb/fabrication/hot_water_sensor_placement.csv) | The parts and their places, if the maker solders the small ones |
| [`…_schematic.pdf`](hardware/pcb/fabrication/hot_water_sensor_schematic.pdf), [`…_assembly_drawing.pdf`](hardware/pcb/fabrication/hot_water_sensor_assembly_drawing.pdf) | For the review and for soldering |
| `hot_water_sensor.kicad_pro`, `.kicad_sch`, `.kicad_pcb` | The design itself, for KiCad 9 |

It carries the 4.7 kΩ resistor, the buzzer with its transistor, and protection against a battery plugged in the wrong way round. The parts in the parts list replace the buzzer board and the loose resistor.

**Soldering it**

1. Solder the small flat parts first, or let the board maker do it. Then solder the plugs and the buzzer, with its + where the board says +.
2. Put stiff wires through the two BAT holes, then set the XIAO on with its 14 pins and solder those wires to its BAT pads.
3. Solder two rows of 7 pins for the radio board. It goes on **face down, with its button at the end marked BUTTON**, and never the other way round. Fit the antenna.
4. Cut the pins below the board to 2 mm or less.
5. With a meter, check that BAT+, 3V3 and 5V are not joined to GND.
6. Power it from USB alone the first time and load the program. Then check plus and minus on the battery lead, unplug USB, and plug the battery in.

| Plug | For |
|---|---|
| BATTERY, JST PH with 2 pins | Lead from the case's spring contacts. Plus and minus are marked. Shops wire these plugs both ways round |
| PROBE, JST XH with 3 pins | 3V = red, D = yellow, G = black |

**In the case,** the board lies on the three posts, held by M2 screws no longer than 5 mm. Screw the case to the wall first, because the board leaves little room at the two end screws.

**Please measure before you order.** We could not confirm the height of the radio board's sockets (8.5 mm assumed), the thickness of the radio boards (1.2 mm assumed), your buzzer's pin spacing (7.6 mm assumed), and the pin order of the SS8550 transistor you get (1 base, 2 emitter, 3 collector).

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0** and **OneWire 2.3.8**. OneWire prints a "fallback mode" warning for this board, which is expected.
3. Open `firmware/hot_water_sensor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

One green blink means that the radio works, and five red ones that it does not. The buzzer beeps once at each start. If it beeps all the time instead, your buzzer board works the other way round: change `BUZZER_ON` in `config.h` to `HIGH`.

## Putting it together

These steps are for the unit wired by hand. With the [circuit board](#circuit-board), leave out steps 3 and 4, and put the board in after the case is on the wall.

First load the firmware and try everything on the table. Put the probe in a cup of hot water, above 50 °C: within about two minutes it should beep twice.

![Inside of the case: buzzer on the left, radio on the right, cable hole in the far wall](docs/images/inside.png)

1. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening.
2. Bring the probe's cable in through the hole. Put a cable tie round it just inside the wall, so that it cannot be pulled out.
3. Stick the buzzer board onto the two small posts below the slots in the lid with foam tape, facing up.
4. Cut the D0 pin and check it as described under [Wiring](#wiring). Solder everything as in the diagram, insulate every joint, and stick in the radio. Keep the antenna flat along a side wall.
5. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, and do not solder onto the cell itself.
6. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover.
7. **Screw the case to a dry wall with all four screws**, with the cable hole downward: the two pan head screws behind the pack, and the two countersunk ones at the ends of the electronics' bay. See [where to put it](#fitting-it-to-the-geyser). Then screw on the lid.
8. Put the pack's two tabs into the slots, and press the other end down until it clicks. The sensor beeps once.

## Fitting it to the geyser

![Where the saddle and the sensor go](docs/images/where_it_goes.png)

> [!WARNING]
> - Switch the geyser off at its wall switch and let the pipe cool before you touch it. If you ever feel a tingle from a pipe or a tap, stop and call an electrician.
> - Never open the geyser or its terminal cover. There is mains voltage behind it. Keep the probe, its cable and metal ties away from the geyser's wires.
> - Leave the safety valve and its outlet free. Do not strap, tape or cover anything there.
> - Stand on a steady ladder, with somebody holding it.

1. **Find the hot outlet.** It is often marked red. Choose bare metal as close to the geyser as you can, within 5 cm. A plastic pipe or a braided hose further away gets hot only while water runs.
2. **Load the saddle.** Stick 45 mm of the foam strip along the bottom of the channel, and lay the probe on it, against the closed end. It has to stand a little proud and spring back when pressed. Tie its cable to the tongue through the two slots.

   ![Section through the saddle: the pipe lies in the V, and the probe touches it from below](docs/images/saddle_section.png)

   The space below the probe in this picture is for the foam. It presses the probe to the pipe, whatever the pipe's size.
3. **Strap it on** with the two large cable ties in their grooves. Pull them snug by hand, just until it does not turn. Do not use a tie gun or pliers, and do not use steel ties, which can pull much harder than the saddle was checked for. Let the cable leave downward.
4. **Close the foam sleeve** over the saddle and the pipe, and tape it shut. Without it, the probe also feels the air of the room.
5. **Mount the sensor in a dry place.** The case is not waterproof. Outside the bathroom is best, with a 3 m probe. Otherwise put it high up, far from the shower, and expect damp air to shorten its life. Turn it so that the cable leaves downward and hangs in a loop, and water drips off instead of running in. Use all four wall screws.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The sensor has its own card there.
2. **Find `hot_c`.** Switch the geyser on and use no water. When its heating lamp goes out, wait ten minutes and take the pack out and in again: the sensor reports as it starts. Note `temperature_c`, and set `hot_c` about 5 °C below it. If that is under 35 °C, the saddle is too far from the tank or not tight.
3. **Find `max_run_min`.** Now switch the geyser off and still use no water. When `hot_water` turns to no, read `run_time_min`: that is how long your pipe stays hot. Set `max_run_min` longer than that and longer than your usual bathing time, or you will be reminded of a geyser that is already off.

If the pipe stays hot for many hours after switching off, the reminder does not suit your geyser. Set `max_run_min` to 1440 and use only the sign that the water is hot.

The sensor reports every half hour, and within about a minute when something changes:

| Name | Meaning |
|---|---|
| `temperature_c` | the pipe |
| `hot_water` | the pipe is above `hot_c`. It turns to no when it is 3 °C below |
| `left_on` | it has been hot for longer than `max_run_min` |
| `run_time_min` | how long it has been hot, or was the last time. The receiver calls it "Run time" |
| `sensor_fault` | the probe has not answered for 10 minutes. The two answers above are then left out |

A pause of less than half an hour, as when a bath empties the tank, does not start the time again.

### Settings

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 1800 | Time between reports |
| `hot_c` | 45 | The water counts as hot when the pipe is above this |
| `max_run_min` | 120 | Hot for longer than this brings the reminder |
| `buzzer` | 1 | 0 for no beeps |

The first values are our guesses. Change them on the receiver's web page, over LoRaWAN, or by USB: take the probe off the pipe, connect the XIAO, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. Closing the Serial Monitor starts the sensor again.

### Other water heaters

- **Instant heaters,** electric or gas, warm the pipe only while water runs. `hot_water` then means that somebody is using it. Keep the saddle, its ties and the cable away from flames and flue gas.
- **Solar water heaters:** the pipe near the tank can stay hot all day, so set `max_run_min` to 1440.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"hot_c": 50}`. `{"link": "receiver"}` goes back to the home receiver.

## Battery

**Expected life: a little over a year on one charge.** This is a calculation and not a measurement. It takes about 3 mAh a day, half of it the cell's own loss, from about 1500 usable mAh, with a measurement every minute and a report every half hour. A weak radio link, many beeps and a hot place shorten it.

There is no solar panel, because bathrooms are too dark for one. To charge:

1. Press the button at the pack's end toward the pack, and lift that end out. The probe and its cable stay where they are.
2. Take the pack to another room, and plug in a standard USB-C cable and charger. It takes two to three hours.
3. Tabs in first, then press the other end down until it clicks.

The sensor does not watch anything while the pack is out, and starts its count afresh afterwards. The receiver says when the battery is low. It cannot show that the pack is charging: the light on the charger board does that.

> [!WARNING]
> - **Never charge the pack in a bathroom or while it is in the sensor on the wall.** A charger is mains equipment and does not belong near water.
> - Charge where you can see it, on a hard surface, at room temperature. The charger gets warm, so keep its slots open.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.

## Limits and cautions

- **You have to hear it.** The beeper is small. The receiver needs mains power, and Boodskap also your internet.
- **Radio.** A geyser's steel tank blocks radio. Do not mount the sensor behind it.
- **Accuracy.** The DS18B20's maker states ±0.5 °C from −10 to 85 °C for the chip. On a pipe the error is larger, and we have not measured it. Many probes sold cheaply hold copies of the chip.
- **Ageing.** Look at the saddle, the ties and the foam every few months, and replace the saddle if it is bent, cloudy or cracked. Ordinary nylon gets brittle in the heat. Hot damp air and some oils, thread sealants and soft PVC can crack polycarbonate, so keep those off it.
- **Battery.** Do not use a swollen, dented or unprotected cell, and keep the case dry and away from the hot pipe.
- **Privacy.** The readings tell when somebody is at home and bathes. Reports to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the hot water sensor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 230 x 220 x 75 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This repository is meant as a starting point for a company that wants to develop it further.

**Untested so far:** the circuit board, the printed fits and the latch, how closely the pipe follows the tank on real geysers, how long it stays hot after switching off, the first values of 45 °C and two hours, how the saddle, ties and foam age on a hot pipe, how hard a tie really pulls and how much of that lasts, the radio range from a bathroom, and the real battery life.

**What to improve**

- Record several geysers, vertical and horizontal, through many days with the switch noted by hand, and set the limits from that.
- Tell on from off. A geyser that is on warms up again by itself every few hours, and one that is off only cools. Together with a second probe on the cold inlet, which shows when water is used, the curve could tell the two apart. A clip-on light sensor for the geyser's lamp is another way.
- Learn each home's times, and estimate how many minutes the water still needs.
- A sealed case (IP44 or better) for bathrooms, with a charging contact that stands damp air, and a moulded clip with a stainless spring in place of ties and foam.
- One circuit board with its own certified radio module in place of the two bought boards, and with a charger that watches the cell's temperature. Our [circuit board](#circuit-board) is the step before that. Flame-retardant plastic for the case.
- A secret key for each unit, set at the factory, encrypted reports and signed updates.

**Standards and approvals to look at**

| Subject | Where to start |
|---|---|
| Radio | India: equipment type approval from WPC. Europe: Radio Equipment Directive with EN 300 220. United States: FCC Part 15, on another frequency band |
| Battery | IS 16046 or IEC 62133-2, BIS registration in India, UN 38.3 for transport |
| Electrical safety and fire | IEC 62368-1, and UL 94 for the plastic |
| Water and bathrooms | IEC 60529 for the case's IP rating, and the zones for bathrooms in IEC 60364-7-701 |
| Interference | EN 301 489 for radio equipment |
| Materials and waste | RoHS, and India's e-waste and battery waste rules |

This list is a start and not legal advice. A test laboratory can say what applies to your version and country.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/hot_water_sensor`](firmware/hot_water_sensor) | The program. `hot_water_sensor.ino` and `hot_water_logic.h` are about hot water. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the source of the 3D model in `source` |
| [`hardware/pcb`](hardware/pcb) | The circuit board: KiCad files, files for the board maker, and `board.py`, which placed the parts. You can change the board in KiCad without it |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib) and [OneWire](https://github.com/PaulStoffregen/OneWire), which have MIT-style licenses too.
