#include "bus.h"
void show_seats(){
    printf("Enter the bus no to show the seats\n");
    int bus_no;scanf("%d",&bus_no);
    int idx = -1;
    for(int i =0;i<bus_cnt;i++){
        if(buses[i].bus_id == bus_no){idx = i;break;}
    }
    if(idx == -1){printf("Bus Not Found.\n");return;}
    printf("The available seats for the choosen bus is shown below\n");
    for(ll i =0 ; i<buses[idx].total_seats; i+=2){
        for(ll j =0 ; j<2; j++){
            ll seat_no =i+j+1;
            if(seat_no > buses[idx].total_seats)continue;
            if(buses[idx].aval_seats[seat_no-1])printf("[%d] ---available ",seat_no);
            else printf("[%d] ---not_available ", seat_no);
            // else printf("[X] ");
        }
        printf("\n");
    }
    return;
}
