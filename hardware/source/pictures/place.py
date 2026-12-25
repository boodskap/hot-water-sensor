"""Hangs the model the way it is used, for the cutaway picture.

    python place.py model.json placed.json

model.json is the 3D model as it is exported: the box and the pipe saddle lie flat.
Here the pipe stands upright with the saddle on its right, and the box hangs on
the wall beside it with its cable side down.
"""
import json
import sys

BOX = [[-1, 0, 0, 125], [0, 0, -1, 13], [0, -1, 0, 28]]     # new x, y, z from the old x, y, z and 1
PIPE = [[0, 0, -1, 22.7], [0, -1, 0, -34], [-1, 0, 0, 0]]
ON_PIPE = ("saddle", "probe", "pipe", "strap_1", "strap_2")

model = json.load(open(sys.argv[1], encoding="utf-8"))
for body in model["bodies"]:
    name = body["id"].split("#", 1)[1]
    turn = (PIPE if name in ON_PIPE else BOX) + [[0, 0, 0, 1]]
    old = body["matrix"]                                    # column by column
    body["matrix"] = [sum(turn[r][k] * old[c * 4 + k] for k in range(4)) for c in range(4) for r in range(4)]
json.dump(model, open(sys.argv[2], "w", encoding="utf-8"))
