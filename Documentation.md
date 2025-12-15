What the program is trying to do:
We set out to make the game Minesweeper; a game where the player is trying to find and flag all bombs in a field based on numbers that show the number of bombs around each square. We also set out to add additional features beyond just the base game like a score system, a scoreboard, and a color display.

Assumptions made:
1) all users who enter their names are assumed not to have names smaller than 3 letters 
2) all users who enter their names are assumed not to have a unique name with the same first 3 letters as a different name
3) assumes the user will only enter valid coordinate entries into the user input, ie of the form a07 b23, or j13. This applies for all letters a-z and all numbers 00-26 where single digit numbers have a 0 placed in front of them. Assumes no capital letters will be input when entering coordinates, for example, A07, this is invalid, and assumes the user won't try and input a coordinate outside of the board size, ie a45, this is invalid
   
FlowChart of functions:
Will be as a file in this repository titled: flowChart

Overview of design:

1) The Board:
The board in the game of Minesweeper contains several pieces of information for each tile of the board, whether it is a bomb or not, and if it isn't a bomb, how many bombs are around it, whether the tile has been uncovered to the user, and whether the user has flagged the tile or not. To account for all these pieces of information, while being able to pull a specific piece of information from a group (like whether a space is covered piece or not) without interacting with any of the other groups of information (like whether that space is a number or a bomb) we designed it with 4 arrays so that information can be easily accessed and updated without interfering with anything else. 
As the user interacts with the game, 2 of the boards are updated, the flag and covered or not arrays (the bomb array, and an array of numbers based on the bomb array are static during the game) then using a display function which specifically picks and chooses what pieces of information to display, the board is then made for the user.

2) Array initialization:
the game begins with the user entering their name for scoreboard purposes
from there the beginning arrays and vars that are needed for user input and for the game itself are made. 
all four arrays are initialized, 
the bomb array that holds where bombs are located 
the flag array that holds what coordinates the user has flagged
the coveredornot array which holds what locations should be revealed to the user
and the numbers array which holds what numbers are on a particular spot based on the bomb array 
(note this is done only after the first move so that a players first move is always good and at the same time a variable is also made storing how many bombs are placed for win coodinates)
all this are initialized, filled with zeros, then bombs are randomly populated and the number array is created based on it
the bomb array is made by randomly creating coordinate pairs that is then given a bomb, this repeats in a loop until the desired number of bombs (a scaler times the boardsize) has been reached
the number array is made going through every coordinate in the number array and then checking all 8 tiles (in the bomb array) around each coordinate from the number array, then the number of bombs it finds in those 8 tiles, is the number given to that particular coordinate in the number array
the main loop begins 


1) Main Game play loop:
then the user is prompted to input a coordinate to break or flag a spot, in chess board style, ie a07 to represent column 0, row 7 
the coordinate is then converted from this string format to two strings containing the numbers that each half represents (ie a07, where a = 0, b = 1 etc is then turned into '00' and '07') this format is one that the program can use when passing it into arrays to check various conditions.

if this move is the first move of the round, then the program checks to see if there is a bomb on that tile. If there is one, the bomb will be moved to the top left of the board, along with the whole radius around that one bomb
in order to keep the game fair. This feature comes straight from the original minesweeper.

if they flag, and the coordinates are input to the flag array for where they want to flag, and the flag array is updated and the displayboard function is shown

displayBoard function: loops through a double for loop of size 'boardsize' so all entries are considered, and if that particular coordinate has a 1 on the covered or not array it display something on that tile to the user: 
if the bomb array of that coordinate has a bomb, displays an X, which is red
if the number array of that coordinate has a number, displays the number, where each number is given a unique color to make the game more playable
if the number array of that coordinate has a zero, it displays a '-' to show a blank tile which is grey

if the flag they place is on a bomb, (ie the coordinate to place the flag in the bomb array has a bomb there) then a var, numberOfbombsGuesscorrect, is updated and increased, once this number equals the number of bombs placed, then the user wins. a user can also remove a flag if they desire

if they choose to select a coordinate to break, then it checks several things: 

if that spot has a value in the number array, then it displays that number, updating the covered or not array of that coordinate, 
if that square has no number in the number array (ie 0), and the bomb array doesnt have a bomb in that position either, then it is a blank spot and the exposingCoveredarray function is called, which finds and reveals all connected blank spots to the one the user selected along with one additional space past it.

exposingCoveredarray function: first the user input coordinate is first added to a vector as a single string in 'listTocheck' then runs on a loop of while 'listTocheck' is not empty which takes each coordinate in that list, checks all 8 tiles around it (at the same time exposing them to the user through updating the covered or not array) and if in one of those 8 tiles it finds another blank space (by considering the number array) it adds the coordinates of that blank space to the 'listTocheck' 
once all 8 tiles are considered, it then removes that coordinate it was considering from the 'listTocheck' as it has been checked now. once the list is empty, it has found all the blank spots and revealed all the necessary spots to the user. 

if the user selected coordinate has a bomb in the bomb array, then the game is over.

Note: on first user selected point: if the first point a user selects is a bomb, that bomb is moved to the top left corner of the board to make the game more playable, this also matches what the real game of Minesweeper does.

this loop repeats until either the the user selects a bomb or all bombs are flagged which ends the game

the user score is then calculated with a combination of the time that is taken to play the game and the number of moves, this is then combined with the username in a string called newEntry that would then be added to the gamescore.txt file

4) Gamescore file:
first a file object is created to get lines from the highScores.txt, 
a vector is created called filecontents where each line from the file is pulled and placed, 
it then checks the contents of all the entries of filecontents to see if any of the entries first three letters match the first three letters of the newEntry string, then if that is found to be true the program assumes that that is the same person playing and well remove the entire in the filecontents that "matches", replacing it with newEntry, this is so if a player plays the game several times through, they get there score updated and can see that process. then the object that opened the file is closed, and a new object to add things to the file is created, where then the entire contents of the vector is copied in. and then the file is closed

finally the user is asked if they want to play again, as the whole game is in a while loop, if they say yes, it loops back over, if no, then it breaks out 


5) Analysis:
The game preforms how we imagined it would. Some of the things that we wish it could have had were a more dynamic control system to make up for the lack of mouse input, or a way to change the board size between each round of gameplay (this would take restructuring quite a bit of the game). 

We functionalized quite a bit in our design in order to keep things organized, but avoided using the class system. The reason for this is that every single element of the board interacts with eachother enough that there would essentially be no reason to do so. The exposing convered squares function is comically, extremely large. And it is in fact made up of 8 very similar if statements, so why was it not functionalized further? The reason for that is edge checking, and function input limits. Essentially, in order to make a "standard" version of the repeated if statement in that function, it would need to hold the information of where relative to the "selected" square that we are searching. Within the statements, these are the '-1' and '+1' in checking array[variable - 1[]var + 1] . That is all well and good, as they could be integer values. However, the four boolean values for each edge were also to be checked. This would require all four values to be passed into the function, regardless of if they are relevant to that orientation with the "selected" point/points. We mentioned dynamic board shapes in our design meeting, such as a rectangle or an L shape. This would have posed an issue for one main reason - edge checkers. Their logic currently runs using a single "boardsize" value, and checking the edges of an L would be far more complicated. Rectangles would have been achievable (by making two ints for boardsideL) but not enriched gameplay at all. We gave ourselves quite a bit of trouble with our user input form, requiring much switching between string and int. The idea to put the whole entry into one move for the user was had after we realized just how annoying the game was to play by putting an "x" and "y" coordinate in individually. Collumn letters allow for some differentiation for the player, which makes it easier to quickly determine ones move. We preserved the two digit numbers for the left side because it made our logic easier, and also looked very even and well filled out to the eyes on the board. 

References:
Reference #1:
all the file work (the entire 'fileEditor' function) and work with vectors (which was used in the 'exposingCoveredsquares' and 'fileEditor' function)
was done with help of the textbook (Introduction to Programming and Data Structures with c++ 5e), specifically chapters 13 (File Input and Output) and 12 (Vectors) 

Reference #2:
the work with changing the color of the console output was done with the help of cplusplus.com here:
https://cplusplus.com/forum/beginner/88433/
