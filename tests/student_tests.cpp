// Input order (scrambled on purpose):
//   31 Library        5
//   24 Computer Lab   5
//    7 library        5   (lowercase l)
//   52 Media Center   9
//   10 Library        5
//    0 (empty name)   5   (ID zero and empty location are valid)
//
// EXPECTED DISPATCH ORDER (written before running):
//   1. 52 Media Center   9   -> highest count beats every tie
//   Then the five rooms tied at 5 requests, by location, then ID:
//   2.  0 (empty)        5   -> empty string sorts before any name
//   3. 24 Computer Lab   5   -> "Computer Lab" < "Library"
//   4. 10 Library        5   -> same name as 31, smaller ID first
//   5. 31 Library        5
//   6.  7 library        5   -> case-sensitive: 'L' (76) < 'l' (108)
//   Then the heap is empty, so one more take returns nullopt.

#include "../RoomDispatch.h"
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

struct Expected {
    unsigned id;
    std::string location;
    unsigned requests;
};

static void printLine(std::size_t n, unsigned id, const std::string& location,
                      unsigned requests) {
    std::cout << "  " << n << ". " << id << " | "
              << (location.empty() ? "(empty)" : location) << " | "
              << requests << '\n';
}

int main() {
    std::vector<RoomLoad> rooms{
        {{31, "Library"}, 5},
        {{24, "Computer Lab"}, 5},
        {{7, "library"}, 5},
        {{52, "Media Center"}, 9},
        {{10, "Library"}, 5},
        {{0, ""}, 5}
    };

    const std::vector<Expected> expected{
        {52, "Media Center", 9},
        {0, "", 5},
        {24, "Computer Lab", 5},
        {10, "Library", 5},
        {31, "Library", 5},
        {7, "library", 5}
    };

    // 1. Print the expected order BEFORE running anything.
    std::cout << "EXPECTED dispatch order (id | location | requests):\n";
    for (std::size_t i = 0; i < expected.size(); ++i)
        printLine(i + 1, expected[i].id, expected[i].location, expected[i].requests);
    std::cout << '\n';

    // 2. Run the heap operations and record what actually comes out.
    buildRoomHeap(rooms);
    std::vector<RoomLoad> actual;
    for (std::size_t i = 0; i < expected.size(); ++i) {
        const auto next = takeBusiest(rooms);
        if (!next) break;
        actual.push_back(*next);
    }
    const bool emptyAfter = !takeBusiest(rooms).has_value();

    // 3. Print the actual order AFTER the tests.
    std::cout << "ACTUAL dispatch order (id | location | requests):\n";
    for (std::size_t i = 0; i < actual.size(); ++i)
        printLine(i + 1, actual[i].room.id, actual[i].room.location,
                  actual[i].openRequests);
    std::cout << '\n';

    // 4. Compare.
    int failures = 0;
    if (actual.size() != expected.size()) {
        std::cout << "FAIL: expected " << expected.size() << " rooms, got "
                  << actual.size() << '\n';
        ++failures;
    }
    for (std::size_t i = 0; i < actual.size() && i < expected.size(); ++i) {
        const bool ok = actual[i].room.id == expected[i].id &&
                        actual[i].room.location == expected[i].location &&
                        actual[i].openRequests == expected[i].requests;
        std::cout << (ok ? "PASS" : "FAIL") << ": take " << i + 1 << '\n';
        if (!ok) ++failures;
    }
    if (emptyAfter) {
        std::cout << "PASS: empty heap returns nullopt\n";
    } else {
        std::cout << "FAIL: expected nullopt from an empty heap\n";
        ++failures;
    }

    std::cout << (failures == 0 ? "All tie tests passed\n" : "Some tests failed\n");
    return failures == 0 ? 0 : 1;
}