# Notes for whoever works on this next

**How it fits together**
- One page, no framework. `python3 source/build.py` puts the audio and character art into `source/game/src.html` and writes `index.html`, which GitHub Pages serves from `main`.
- Online play and the leaderboard use Firebase project `euchre-edbee` (Realtime Database and anonymous sign-in, free plan). The host's device runs the game; guests send moves. Rules are in `source/firebase/database.rules.json` and are published by hand in the Firebase console.
- The Claude artifact copy can't reach Firebase, so test online play at the live link.

**Decisions so far**
- The game always opens on the main menu. The header has Menu on the left, and Rules on the right at the table.
- One unfinished single-player game is kept per difficulty (`SV`, saved in `euchre1` in the browser). Leaving a game never costs anything. Starting a Medium game over counts the old one as a loss.
- Tips and undo on Easy only. Only Medium games count on the leaderboard. Games with friends don't count.
- Up to four people online; the computer plays empty seats.
- Characters: 3D cartoon style (`final.py 6`). Bruno and Remy are male, Ruby and Olive are female, and their clothes match.
- Cards: Bruno is every king, Ruby (red suits) and Olive (black suits) the queens, Remy every jack. `cards.py` draws them in two moods, calm and celebrating. Trump cards shimmer, bowers get a gold edge, and royalty leaps out of the frame when played.
- Look: modern, elegant and flashy, easy to use on a phone. It must fit an iPhone screen without scrolling during play.
- Show changes to the owner before replacing the live `index.html`.

**Ideas not done yet**
- Hard is only a little tougher than Medium (a solid player wins about 45% against 50%).
- Not yet tested on a real iPhone. A hosted game pauses if the host's phone locks.
- Win and loss stats, table colours and card backs.
