#include <stdio.h>   // printf, fopen, fgets, fclose
#include <stdlib.h>  // atoi (turns text like "57" into the number 57)

// #define creates a named constant. Before compiling, the compiler replaces
// every MAX_ID in the code with 1000. All IDs in the input are below
// 1000, so this is how many counters we need.
#define MAX_ID 1000

int main()
{
    
    int maxVal = 0;

    // ------------------------------------------------------------------
    // Step 1: Open the file
    // ------------------------------------------------------------------
    // fopen returns a "FILE pointer", a handle we use to read the file.
    // "r" means read mode. If the file can't be found, fopen returns
    // NULL, so always check for that before using it.
    FILE *fptr = fopen("input.txt", "r");
    // FILE *fptr = fopen("input.txt", "r");   // swap to this for the real puzzle
    if (fptr == NULL) {
        printf("Error opening file\n");
        return 1; // a non-zero return value means "something went wrong"
    }


    // ------------------------------------------------------------------
    // Step 2: Count how many times each ID appears
    // ------------------------------------------------------------------
    // A string in C is just an array of characters. fgets reads ONE line
    // into this buffer and overwrites it on every call, so it only ever
    // holds the current line, not the whole file.
    char line[100];

    // One counter per possible ID. The ID itself is used as the index:
    //   counts[57] = how many times 57 appeared
    //   counts[43] = how many times 43 appeared
    // "= {0}" sets every element to 0. Without it the array would hold
    // random leftover values from memory (C doesn't clear it for you).
    int counts[MAX_ID] = {0};

    // fgets returns NULL when there are no more lines, which ends the loop.
    // sizeof(line) tells fgets the buffer size, so it never writes past it.
    while (fgets(line, sizeof(line), fptr) != NULL)
    {
        // line holds text such as "57\n". atoi converts it to the int 57.
        // (atoi stops at the first non-digit, so the "\n" is ignored.)
        int id = atoi(line);

        // C does NOT check array bounds. Writing to counts[5000] would
        // silently corrupt memory, so make sure the index is valid first.
        if (id >= 0 && id < MAX_ID) {
            counts[id]++; // same as: counts[id] = counts[id] + 1;
        }
    }

    // Close the file when you're done with it.
    fclose(fptr);

    // ------------------------------------------------------------------
    // Step 3: Find the three IDs with the highest counts
    // ------------------------------------------------------------------
    // The idea: scan all counters and pick the biggest one. Do that three
    // times, but skip the IDs that have already been picked.
    //
    // top[0] = most common ID, top[1] = second, top[2] = third.
    // Start them at -1 ("nothing picked yet"). -1 can never be a real ID,
    // so it won't accidentally match one when we check "already picked?".
    int top[3] = {-1, -1, -1};

    for (int k = 0; k < 3; k++) // k is the place we're filling: 0, 1, 2
    {
        // best = the ID with the highest count found so far in this scan.
        // -1 means we haven't looked at any ID yet.
        int best = -1;

        for (int id = 0; id < MAX_ID; id++)
        {
            // Skip IDs that already won an earlier place.
            // "continue" jumps straight to the next id in the loop.
            if (id == top[0] || id == top[1] || id == top[2]) {
                continue;
            }

            // The first ID we look at becomes the best so far automatically.
            // After that, an ID only replaces it if its count is higher.
            if (best == -1 || counts[id] > counts[best]) {
                best = id;
            }
        }

        // The scan is finished, so best is the winner for this place.
        top[k] = best;
        printf("#%d: ID %d appears %d times\n", k + 1, best, counts[best]);
    }

    // ------------------------------------------------------------------
    // Step 4: Multiply the three IDs together
    // ------------------------------------------------------------------
    // An int usually holds values up to about 2.1 billion. Three IDs near
    // 999 multiply to about 1 billion, which is close to that limit.
    // Casting to (long) does the multiplication with a bigger type, to be safe.
    // %ld is the printf format for a long (%d is for an int).
    long product = (long)top[0] * top[1] * top[2];
    printf("Product: %ld\n", product);

    return 0; // 0 means "the program finished successfully"
}
