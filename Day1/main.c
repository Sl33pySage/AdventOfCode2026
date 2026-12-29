/* --- Day 1: Dusty Shed ---

"So, you know how we've been having such bad weather?" The Elf's hat is almost
blown off her head as she leads you further into the outskirts of the North Pole
complex. "The planes haven't been able to fly for a while, which means we're
getting quite low on supplies. If we don't get new parts soon, we won't have
time to make all the presents for Christmas!"

She leads you around a corner and toward a building you've never been inside.
"Of course, we haven't always used planes." You almost trip over a long piece of
metal as she slowly pushes open a rusty door on the side of the building. It
takes your vision a few moments to adjust to the darkness; at first, all you can
make out is dust and cobwebs.

"That brings us to our backup plan." You finally manage to resolve the large
machine in the middle of the room: it's a giant Christmas train! Elves are
hurriedly cleaning, organizing, loading, and otherwise preparing the train for
immediate departure.

The Elf carefully leads you through the chaos. "There's an old rail network that
reaches enough of the important facilities near here to get us what we need, if
you're quick." Clearly, the Elves have already decided that you will be going on
this mission.

To save Christmas, the Elves need you to return with the supplies they need by
December 12th.

Collect stars by solving puzzles. Two puzzles will be made available on each
day; the second puzzle is unlocked when you complete the first. Each puzzle
grants one star. Good luck!

There are only six more types of things that the Elves need to find and load on
the train before it can depart. All of the crates, tanks, boxes, and bins are
labeled with the ID number of the type of thing they contain; the Elves have
even found a list of each container's ID number (your puzzle input) for you to
reference.

Unfortunately, although there was clearly a careful inventory management system
at work here once, those records seem to have been lost, and so nobody remembers
what each ID actually means.

You approach a group of Elves searching for the contraptions, gizmos, and
apparatuses. They have had no luck searching through the hundreds of crates, but
one of the Elves seems to recall that they used to have a lot of apparatuses and
gizmos and contraptions.

Maybe there's a faster way to find what they're looking for: identify the three
most common IDs in the list. For example:

57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76

In this list, the three most common IDs are 76, 57, and 43. Surely, these are
the IDs for the gizmos, contraptions, and apparatuses! (Multiplying these IDs
together gives 186276.)

int Ids[21] = {57, 57, 55, 57, 76, 78, 57, 45, 43, 78, 43,
                 76, 43, 78, 57, 45, 57, 76, 43, 43, 76};
int mostCommonIds[3] = {76, 57, 43};

Analyze your list of IDs. What do you get if you multiply together the three IDs
which appear most often?*/

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// Helper function required by qsort to sort integers ascending
int compare_ints(const void *a, const void *b) {
  int arg1 = *(const int *)a;
  int arg2 = *(const int *)b;
  return (arg1 > arg2) - (arg1 < arg2); // Safe against integer overflows
}

int main(int argc, char *argv[]) {
  int count = 0;

  FILE *file = fopen("input.txt", "r");
  if (!file) {
    perror("Error opening file!");
    return 1;
  }

  int nums[5000];
  int n = 0;

  // 1. Read all numbers from input.txt
  while (n < 5000 && fscanf(file, "%d", &nums[n]) == 1) {
    n++;
  }

  if (n == 0) {
    printf("No numbers found.\n");
    return 0;
  }

  // 2. Sort the array identical numbers are next to each other
  qsort(nums, n, sizeof(int), compare_ints);

  // 3. Track the top numbers and their frequencies
  int top_num[3] = {0, 0, 0};
  int top_cnt[3] = {0, 0, 0};

  int j = 0;
  while (j < n) {
    int current_val = nums[j];
    int count = 0;

    // Count how many times current_val repeats consecutively
    while (j < n && nums[j] == current_val) {
      count++;
      j++;
    }

    // Insert into the top 3 leaderboard if count is high enough
    if (count > top_cnt[0]) {
      top_cnt[2] = top_cnt[1];
      top_num[2] = top_num[1];
      top_cnt[1] = top_cnt[0];
      top_num[1] = top_num[0];
      top_cnt[0] = count;
      top_num[0] = current_val;
    } else if (count > top_cnt[1]) {
      top_cnt[2] = top_cnt[1];
      top_num[2] = top_num[1];
      top_cnt[1] = count;
      top_num[1] = current_val;
    } else if (count > top_cnt[2]) {
      top_cnt[2] = count;
      top_num[2] = current_val;
    }
  }

  // 4. Print results
  printf("Top 3 most common numbers:\n");

  for (int s = 0; s < 3 && top_cnt[s] > 0; s++) {
    printf("%d. Number %d (appeared %d times)\n", s + 1, top_num[s],
           top_cnt[s]);
    printf("top_num: %d\n", top_num[s]);
  }

  printf("total: %d\n", top_num[0] * top_num[1] * top_num[2]);
  // Buffer to hold one line at a time (256 character max)
  // char line[256];

  // Read line by line until fgets returns NULL (End of File)
  // while (fgets(line, sizeof(line), file) != NULL) {
  //  printf("%s", line);
  //  for (int i = 0; i < sizeof(line); i++) {
  // TODO: find a way to sort the numbers in input
  // }
  // printf("count: %d\n", count);
  //}
  fclose(file);
  return 0;
}
