/*
Expanding on what you have learned, write a program that lists the
instructions for a computer to find the upstairs bathroom, discussed
in §1.1. Can you think of any more steps that a person would
assume, but that a computer would not? Add them to your list. This
is a good start in “thinking like a computer.” Warning: For most
people, “go to the bathroom” is a perfectly adequate instruction. For
someone with no experience with houses or bathrooms (imagine a
stone-age person, somehow transported into your dining room) the
list of necessary instructions could be very long. Please don’t use
more than a page. For the benefit of the reader, you may add a short
description of the layout of the house you are imagining.

*/

#include <iostream>
int main () {
std::cout << 
"1.Stand up\n \
2. Put your hand on the chair and apply force(push it)\n\
3. We will define walk as the consecutive forward motion of your legs\n\
4. Walk toward along the hallway, towards the stairs (ie consecutive wooden structures rising up) on the left in the wall,\
if you see a table (ie a wooden structure standing on 3 or 4 legs), stop walking, turn 45 degreees and restart walking.\n\
5. Stop walking when you are 1 step away from the stairs\n\
6. Now rotate your body 90 degrees towards your left\n\
7. Now raise any one of your leg up and put it down on a stair(1 level up), now raise your other leg and repeat the motion until\
you reach the top of the stairs. On reaching the top, stop.\
8. Rotate your body 45 degrees and  put your finger on a plastic structure called a switch and press on its bottom.\
9. Rotate back 45 degrees and continue walking until you reach a door(wooden structure like a large slab), push it open and step inside.\
10. Again turn 45 degrees and turn on the switch, then rotate back to orignal position. You are now in the bathroom.";

return 0;
}
