# Online Ticket Booking System (CCA201 Assignment 2, Part A)

Simulation of 20 users booking 10 seats at the same time.

- booking_no_sync.cpp: without synchronization (shows the race condition)
- booking_with_sync.cpp: with a mutex lock (fixes the race condition)

Compile: g++ -std=c++11 -pthread booking_no_sync.cpp -o booking_no_sync
Run: ./booking_no_sync

Compile: g++ -std=c++11 -pthread booking_with_sync.cpp -o booking_with_sync
Run: ./booking_with_sync
