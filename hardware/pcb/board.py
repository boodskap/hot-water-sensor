"""Hot water sensor board for the shared indoor case. x and y are the case's own (as in case.part.txt)."""
from boardkit import Board, run
b = Board("hot_water_sensor", "Hot water sensor board",
          outline=[(-32.4, 41.7), (-31.2, 41.7, .5), (-31.2, 44.2), (-25.2, 44.2), (-25.2, 41.7, .5), (32.4, 41.7), (32.4, 70.7), (-32.4, 70.7)],
          radius=0.6, holes=[(29.6, 43.9, 2.2), (-21.0, 43.9, 2.2), (-20.2, 59.6, 2.2)],
          notes=["Pins as in hot_water_sensor.ino: D0 probe, D6 buzzer (LOW = on). D7 is free."])
b.core(xiao=(4.5, 57.0), wio=(23.1, 57.0), rot=0, d0="PROBE", d6="BUZZER", d7=None)
b.battery(plug=(-29.0, 48.0), fet=(19.6, 64.2), res=(24.4, 64.2))
b.radio_caps(c10u=(19.6, 60.4), c100n=(24.4, 60.4))
B = "Temperature probe (DS18B20) on the hot pipe"
# Its cable comes in through the wall at x = -26, so nothing tall stands there.
b.jst("J2", "XH", 3, "PROBE", {1: "+3V3", 2: "PROBE", 3: "GND"}, (-18.4, 66.3), 0, {1: "3V", 2: "D", 3: "G"}, B)
b.res("R2", "4.7k", {1: "+3V3", 2: "PROBE"}, (-8.0, 65.6), 90, block=B)
B = "Buzzer"
b.pnp_switch(2, "BUZZER", "BUZZ+", q=(-8.4, 60.6), rb=(2.2, 51.0), rp=(6.8, 51.0), block=B)
b.add("BZ1", "Device:Buzzer", "Buzzer_Beeper:Buzzer_12x9.5RM7.6", "3V active", {1: "BUZZ+", 2: "GND"}, (-15.8, 51.5), 0, "Active 3 V, 12 x 9.5 mm, pins 7.6 mm", "Active buzzer 3 V, 12 mm, at most 30 mA", B, {1: "+"})
b.add("D1", "Diode:1N4148W", "Diode_SMD:D_SOD-123", "1N4148W", {1: "BUZZ+", 2: "GND"}, (-21.6, 53.2), 90, "1N4148W", "Diode, SOD-123, takes the buzzer coil's kick", B)
run(b)
