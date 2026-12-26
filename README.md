# Euchre

Learn and play euchre in the browser: **https://teep-k.github.io/euchre/**

- `index.html` is the finished game that the link serves. It is built, so don't edit it by hand.
- `source/game/src.html` is the game's code and design.
- `source/characters/` holds the 3D characters: `render.c` draws them, `final.py` makes every expression.
- `source/audio/voices.mp3` is the character voices.
- `source/firebase/database.rules.json` is who may read and write what online.

To rebuild the game after a change: `python3 source/build.py`
To redraw the characters: in `source/characters`, `gcc -O3 -march=native -ffast-math -o render render.c -lm` and then `python3 final.py 6` for the players, or `python3 cards.py` for the card royalty.
