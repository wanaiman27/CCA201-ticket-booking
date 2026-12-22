// Ticket Booking WITH synchronization (mutex lock) 
// Same program as booking_no_sync.cpp, but a mutex lock protects the
// critical section, so only ONE user can book at a time.

#include <cstdio>
#include <thread>
#include <mutex>
#include <chrono>

const int TOTAL_SEATS = 10;
const int NUM_USERS = 20;

int available_seats = TOTAL_SEATS;   // shared data: seats left
int total_booked = 0;                // shared data: tickets sold
std::mutex lock;                     // the lock

void book_ticket(int user) {
    printf("User %d waiting for lock\n", user);
    lock.lock();                                                    // ENTER: take the lock
    // critical section (protected) 
    if (available_seats > 0) {                                      // 1. check
        int seat = TOTAL_SEATS - available_seats + 1;               // 2. pick seat
        std::this_thread::sleep_for(std::chrono::milliseconds(50)); // 3. payment delay
        available_seats = available_seats - 1;                      // 4. update seats
        total_booked = total_booked + 1;                            // 5. count ticket
        printf("User %d booked seat %d\n", user, seat);
    } else {
        printf("User %d: sold out\n", user);
    }
    lock.unlock();                                                  // EXIT: give back the lock
}

int main() {
    printf("=== WITH mutex lock ===\n");
    printf("Seats: %d, Users: %d\n\n", TOTAL_SEATS, NUM_USERS);

    std::thread users[NUM_USERS];
    for (int i = 0; i < NUM_USERS; i++)
        users[i] = std::thread(book_ticket, i + 1);   // start each user
    for (int i = 0; i < NUM_USERS; i++)
        users[i].join();                              // wait for all users

    printf("\n--------------------------------\n");
    printf("Total seats      : %d\n", TOTAL_SEATS);
    printf("Tickets sold     : %d\n", total_booked);
    printf("Seats left       : %d\n", available_seats);
    if (total_booked == TOTAL_SEATS && available_seats == 0)
        printf("RESULT: CORRECT! No overselling\n");
    else
        printf("RESULT: WRONG (should not happen with the lock)\n");
    return 0;
}
