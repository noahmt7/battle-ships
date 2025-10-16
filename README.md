Game Title: Battle Dinghies 

Game Description:
This is a two-player interactive game developed for UCFK4 microcontroller boards.
This game uses the LED matrix, navswitch and IR communication to allow players to compete against each other.

Game Instructions:
When the program starts, both players are prompted to "Press nav to start". 
Once nav-button is pressed by either player, both LED matrix display a uniquely randomised grid with dinghies; 1x single dinghy, and 2x double dinghies.
The grid is shown for 5 seconds, then a random player is automatically selected to start their turn.

A players turn is indicated as the blue LED turns on and the LED matrix displays a flashing red light; which is the cursor. This means that they are the attacker.
The opponent's display LED matrix shows their dinghies at all times, until they are in play as attacker.

On attackers turn:
Use the navswitch to move the cursor on the LED matrix to select a position.
Previous attempts are displayed on the LED matrix, so you must choose a new position to fire at.
Press the navswitch push to fire at the selected position.
The IR transmitter sends the shot coordinates to the opponent's board.

If the shot is missed the attackers turn is over, and the opponent is in play.
If the shot is hit the attackers blue LED will flash fast, and then the opponent is in play.
Once a full dinghy is hit the blue LED will flash fast, stop and then flash again. Then it is the opponent's turn.

The game ends once a player has hit all opponents's dinghies.

AI statement: 
AI tools like ChatGPT were used to determine the program structure and detect potential code smells.
