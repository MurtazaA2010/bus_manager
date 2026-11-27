#include "bus.h"
void cancel_ticket(){
    printf("Enter your name(used in the ticket) to cancel your ticket.\n");
    char name[100];scanf("%99s",name);
    ll name_idx= -1;
    for(ll i =0 ; i<ticket_count; i++){
        if(strcmp(tickets[i].name, name) == 0){name_idx = i;printf("Ticket No: %lld | Bus ID: %lld | Seat No: %lld\n",tickets[i].tick_id,tickets[i].bus_id,tickets[i].seat_no);}
    }
    if(name_idx ==-1){printf("No ticket found with this name.\n");return ;}
    printf("Enter your Ticket No to cancel your ticket.\n");
    ll tick_no;scanf("%lld",&tick_no);
    ll idx = -1;
    for(ll i =0;i<ticket_count;i++){
        if(strcmp(tickets[i].name, name) ==0 && tickets[i].tick_id == tick_no){idx=i;break;}
    }
    if(idx == -1){printf("Ticket Not Found.\n");return;}
    ll bus_id = tickets[idx].bus_id;
    ll seat_no = tickets[idx].seat_no;
    for(ll i =0;i<bus_cnt;i++){
        if(buses[i].bus_id == bus_id){buses[i].aval_seats[seat_no-1]=1;break;}
    }
    for(ll i =idx;i<ticket_count-1;i++){tickets[i]=tickets[i+1];}
    ticket_count--;
    save_data();
    printf("Ticket Cancelled Successfully.\n");
}