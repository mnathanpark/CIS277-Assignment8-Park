#include "RoomDispatch.h"


bool higherPriority(const RoomLoad& a, const RoomLoad& b) {
    if (a.openRequests != b.openRequests) {
        return a.openRequests > b.openRequests;
    }

    if (a.room.location != b.room.location) {
        return a.room.location < b.room.location;
    }

    return a.room.id < b.room.id;
}


void siftDown(std::vector<RoomLoad>& heap, std::size_t i, std::size_t size) {
    while (true) {
        std::size_t left = 2 * i + 1;
        if (left >= size) break;

        std::size_t best = left;
        std::size_t right = left + 1;
        if (right < size && higherPriority(heap[right], heap[left]))
            best = right;

        if (!higherPriority(heap[best], heap[i])) break;

        std::swap(heap[i], heap[best]);
        i = best;
    }
}


void buildRoomHeap(std::vector<RoomLoad>& rooms) {
    for (std::size_t i = rooms.size() / 2; i-- > 0; )
        siftDown(rooms, i, rooms.size());
}

std::optional<RoomLoad> takeBusiest(std::vector<RoomLoad>& heap) {
    if (heap.empty()) {
        return std::nullopt;
    }

    RoomLoad top = heap[0];
    heap[0] = heap.back();
    heap.pop_back();
    
    if (!heap.empty()) {
        siftDown(heap, 0, heap.size());
    }

    return top;
}