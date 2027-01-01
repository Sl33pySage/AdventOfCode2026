/*
 *--- Day 2: Fulminating Farmland ---

You ride the train to its first stop: a large farm surrounded by fields. The
Elves explain that you're not actually here for anything the farm grows;
apparently, this farm also collects thunder from passing storms. This explains
the surprisingly rumbly crates being loaded onto the train.

In an attempt to distance yourself from the noise, you take a walk and explore
some of the farm. After a few minutes, you come across some Elves tinkering with
an interesting-looking robot.

From a brief conversation, you learn that the robot's job is to follow a long
series of colorful waypoints, automatically watering, fertilizing, and weeding
as it travels. The Elves are trying to figure out how far the robot's current
program will take it.

The waypoints appear in a repeating pattern of six colors: red (r), orange (o),
yellow (y), green (g), blue (b), and violet (v). The robot starts at a red
waypoint. So, the first few waypoints look like this:

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv...

The robot has a program (your puzzle input) which tells it which color of
waypoint to go to next. The robot always goes to the very next waypoint of the
indicated color. So, if the robot were at a red waypoint, an instruction of o
would cause it to travel a distance of 1 (to the waypoint directly in front of
it), while an instruction of r would cause it to travel a distance of 6 before
it found the next red waypoint.

For example, using ^ to mark the robot's current position, suppose the robot had
a program of obbvb:

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
^ initial robot position

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
 ^ robot travels distance 1 to next orange waypoint

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
    ^ robot travels distance 3 to next blue waypoint

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
          ^ robot travels distance 6 to next blue waypoint

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
           ^ robot travels distance 1 to next violet waypoint

roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
                ^ robot travels distance 5 to next blue waypoint

After these instructions, the robot has traveled a total distance of 16.

Here are a few more examples:

    A robot with program roygbv would travel a total distance of 11.
    A robot with program vbgyor would travel a total distance of 30.
    A robot with program vvvvvv would travel a total distance of 35.

However, the robot's actual program is much longer. Starting at a red waypoint,
what distance would the program cause the robot to travel?
 * */

#include <limits.h>
#include <stdint.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
  // Check if user provided the instructions
  if (argc < 2) {
    printf("Usage: %s <instructions>\n", argv[0]);
    return 1;
  }

  // 1. TODO: Open the input text file stream with (FILE *) When you open
  // input.txt, C gives you a file pointer (FILE *). Think of this pointer as a
  // BOOKMARK that tracks where you currently are in the file.
  // a. When the file first opens, the bookmark sits right before the very first
  // character
  FILE *file = fopen("input.txt", "r");
  // b. Always verify the pointer isn't NULL--If the file is missing or
  // misspelled, NULL is your signal to stop safely instead of crashing.
  if (!file) {
    perror("Error opening file!");
    return 1;
  }
  const char *instructions = argv[1];

  // 2. TODO: Use a reusable "Scratchpad" (The Buffer). Instead of loading the
  // entire file into memory at once, you create a single fixed-size character
  // array (e.g., 256 characters long) to act as a temporary scratchpad
  //  a. Each time you read a line, C copies the text from the file into this
  //  scratchpad, overwriting whatever was there from the previous line.
  // b. This keeps memory usage tiny and constant, whether your Advent of Code
  // file has 10 lines or 100,000 lines.
  char buffer[256];
  int iterator = 0;

  // 3. TODO: Moving the Bookmark (fgets) When you call a line-reading function
  // like fgets(), it reads characters starting at the bookmark and stops as
  // soon as one of the three things happens:
  // a. It hits a newline (\n): It includes the \n in your scratchpad and leaves
  // bookmark sitting at the start of the nextline b. The scratchpad fills up:
  // It stops one character early so it can add a null terminator (\0)--the
  // invisible marker C uses to know where the string ends. c. It hits the End
  // of File (EOF): There is nothing left to read, so it returns NULL, telling
  // your loop to stop.
  while (iterator < 500 && fgets(buffer, sizeof(buffer), file)) {
    iterator++;
    printf("%s", buffer);
  }
  printf("Your instructions: %s\n", instructions);
  //
  // 4. TODO: Processing and Closing: Inside your loop, you do whatever work you
  // need with the current line in the scratchpad (like extracting numbers or
  // printing it) before the next loop iteration overwrites it. Once the loop
  // finishes, closing the file tells the operating system to release the file
  // lock and free up resources.
  fclose(file);
  return 0;
}
