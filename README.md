# CIS277-Assignment8-Park

## Student
Nathan Park

## Design
I want to start the heapsort for loop from the last parent, which is located at index [size() / 2 - 1]. Every leaf of the tree is automatically a valid heap, because they have no children. We then check if the children of the node I am currently looking at are higher priority than the parent. If so, then we swap the two nodes. After the swap, we must also switch our current node to the place where the swap took place. This is to make sure that the swap didn't make the children's heap invalid. We check that all the heaps underneath the parent are also valid after the swap, until we reach a leaf. The next iteration is then started.

I am going to make two helper functions: One to check which node has a higher priority, and another to sift down given a node. The buildRoomHeap function will only have the for loop starting at index [size() / 2 - 1] and call siftDown. 

The takeBusiest function will assign the root of the tree to a vector, then swap the first and last nodes of the vector and delete the last value. However, this means that our heap is potentially invalid, so we must call siftDown again on the root of the tree. We repeat this until our original heap is empty.

## How to Compile
Main file  

g++ -std=c++23 -Wall -Wextra -pedantic main.cpp RoomDispatch.cpp -o main



Student tests file  

g++ -std=c++23 -Wall -Wextra -pedantic tests/student_tests.cpp RoomDispatch.cpp -o student_tests

## How to Run
Main file  

./main



Student tests file  

./student_tests

## Tests and Results
Running main.cpp does produce the desired output below.  

10 | Library | 9\
11 | Cafeteria | 7\
52 | Media Center | 6



The validator result showed all tests passed.  

PASS empty\
PASS one room, zero requests\
PASS two rooms\
PASS lecture example, stop after three\
PASS lecture example, drain the heap\
PASS ties by location and numeric ID\
PASS left child only during repair\
PASS already heap ordered, build only\
PASS unsigned boundary values\
9/9 checks passed



Tied count example showed all tests passed.  

EXPECTED dispatch order (id | location | requests):
  1. 52 | Media Center | 9
  2. 0 | (empty) | 5
  3. 24 | Computer Lab | 5
  4. 10 | Library | 5
  5. 31 | Library | 5
  6. 7 | library | 5

ACTUAL dispatch order (id | location | requests):
  1. 52 | Media Center | 9
  2. 0 | (empty) | 5
  3. 24 | Computer Lab | 5
  4. 10 | Library | 5
  5. 31 | Library | 5
  6. 7 | library | 5

PASS: take 1\
PASS: take 2\
PASS: take 3\
PASS: take 4\
PASS: take 5\
PASS: take 6\
PASS: empty heap returns nullopt\
All tie tests passed

## Analysis Questions
First Dispatch Trace:  

| Step | Action | Counts |
|---|---|---|
| start | | `[2, 5, 3, 9, 7, 6, 4]` |
| i = 2 | 3 swaps with better child 6 | `[2, 5, 6, 9, 7, 3, 4]` |
| i = 1 | 5 swaps with better child 9 | `[2, 9, 6, 5, 7, 3, 4]` |
| i = 0 | 2 swaps with better child 9 | `[9, 2, 6, 5, 7, 3, 4]` |
| i = 0, continued | 2 swaps with better child 7 | `[9, 7, 6, 5, 2, 3, 4]` |



Built Tree:  

```
                            9 (10 Library)
                     /                      \
        7 (11 Cafeteria)                      6 (52 Media Center)
          /           \                         /              \
5 (31 Library)   2 (24 Computer Lab)   3 (17 Tutoring)   4 (40 Advising)
```


Count after removing 9:  

Before removal, the heap is `[9, 7, 6, 5, 2, 3, 4]`.

| Moment | Counts |
|---|---|
| After removing 9 and promoting the last record (4, Advising 40) into the root, and `pop_back()` | `[4, 7, 6, 5, 2, 3]` |
| After repair swap 1 (4 swaps with 7) | `[7, 4, 6, 5, 2, 3]` |
| After repair swap 2 (4 swaps with 5) | `[7, 5, 6, 4, 2, 3]` |

After swap 2, the record with count 4 is at index 3, which has no children, so the repair stops.



The new root represents room 11, Cafeteria, with 7 open requests. It was the higher-priority child of the promoted record (7 beats 6), so it moved up into the root.


Before anything was overwritten, `takeBusiest` copied the root, room 10, Library, with 9 requests, into a local variable named `top`. Next, the last record in the vector (room 40, Advising, 4 requests) was copied over the root slot. That overwrote the original Library record in the vector. Then `pop_back()` removed the last slot, which still held a duplicate of the Advising record. The vector shrank from 7 to 6 records, and only one copy of Advising remains, at the root.

The Library record no longer appears in the vector because nothing in the vector holds it anymore. Its slot was overwritten, and the removed slot was only the duplicate. The saved copy in `top` is returned to the caller, which is how `main.cpp` prints `10 | Library | 9`. The record has been removed from the heap but not lost.


Partial Dispatch

Serving three rooms needs one O(n) heap build plus three O(log n) repairs, while sorting the whole directory needs a repair for every one of the n rooms, which is O(n log n).

## AI Use
I used Claude to help the MD formatting in the README.md file. I also used Claude for help in making the test case in tests/student_tests.cpp. When making the student_tests.cpp file, Claude didn't take into account that it was in the tests folder, so I had to change the include line to ../RoomDispatch.h. I checked all outputted code by compiling it to make sure it compiles correctly, and validating the output myself. 