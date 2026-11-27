#ifndef BUS_H
#define BUS_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cjson/cJSON.h>
#define MAX_BUSES 100
#define MAX_TICKETS 1000
#define MAX_SEATS 100
#define MAX 100
typedef long long ll;
typedef struct bus {
    ll bus_id;
    char bus_route[MAX];
    ll total_seats;
    int aval_seats[MAX_SEATS];
} bus;
typedef struct passanger {
    char name[MAX]; ll tick_id; ll seat_no; ll bus_id;
} passanger;
extern bus buses[MAX_BUSES];
extern passanger tickets[MAX_TICKETS];
extern int bus_cnt;
extern int ticket_count;
void save_data();
void load_data();
void add_bus();
void show_seats();
void buy_Tickets();
void cancel_ticket();
#endif