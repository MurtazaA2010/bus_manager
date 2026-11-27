#include "bus.h"
void buy_Tickets(){
    printf("Enter your name\n");
    char pass_name[100];scanf("%99s",pass_name);
    {
        printf("Available Buses\n");
        for (int i =0;i<bus_cnt;i++){
            ll aval_seats = 0;
            for(int j =0;j<buses[i].total_seats;j++)
                aval_seats+=buses[i].aval_seats[j];
            if(aval_seats > 0){
                printf("Bus Id: %lld\n",buses[i].bus_id);
                printf("Bus Route: %s\n",buses[i].bus_route);
                printf("Available Seats: %lld\n",aval_seats);
            }
        }
        printf("Enter Bus ID\n");
        ll inp_id;scanf("%lld",&inp_id);
        int idx = -1;
        for(int i =0;i<bus_cnt;i++){
            if(buses[i].bus_id == inp_id){idx=i;break;}
        }
        if(idx == -1){printf("Bus Not Found.\n");return;}
        ll aval_seats = 0;
        for(int i =0;i<buses[idx].total_seats;i++){aval_seats+=buses[idx].aval_seats[i];}
        if(aval_seats == 0){printf("No Available Seats in this bus.\n");return;}
        printf("Available Seats\n");
        for(ll i =0;i<buses[idx].total_seats;i++){
            if(buses[idx].aval_seats[i])printf("%lld ",i+1);
        }
        printf("\nEnter the sit no you wanna buy.\n");
        ll i =0 ;
        while(i<5){
            ll sit_no;scanf("%lld",&sit_no);
            if(sit_no<1 || sit_no>buses[idx].total_seats){printf("Invalid Seat Number. Try another one.\n");i++;continue;}
            if(ticket_count>=MAX_TICKETS){printf("Ticket limit reached.\n");return;}
            ll tick_id = 1;
            for(int j =0;j<ticket_count;j++)
                if(tickets[j].tick_id>=tick_id)
                    tick_id = tickets[j].tick_id+1;
            if(buses[idx].aval_seats[sit_no-1] == 1){
                printf("Ticket bought succesfully....\n");
                buses[idx].aval_seats[sit_no-1] = 0;
                passanger temp;
                strcpy(temp.name,pass_name);
                temp.seat_no = sit_no;
                temp.bus_id = inp_id;
                temp.tick_id = tick_id;
                tickets[ticket_count++]=temp;
                ll fare = 500;
                printf("Passenger: %s\n",pass_name);
                printf("Ticker Id: %lld\n",tick_id);
                printf("Bus ID: %lld\n",inp_id);
                printf("Seat No: %lld\n",sit_no);
                printf("Fare: %lld\n",fare);
                save_data();
                return;
            }
            else {printf("Seat Already Booked. Try another seat.\n");i++;}
        }
        printf("Maximum tries finished. Try again later.\n");
        return;
    }
}
