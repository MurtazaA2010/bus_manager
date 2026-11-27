#include "bus.h"
void add_bus(){
    printf("Enter the bus Data's To store\n");
    printf("Enter the Route\n");
    char s[100];scanf("%99s",s);
    printf("Enter the total seats\n");
    int tsi;scanf("%d",&tsi);
    if(tsi<=0 || tsi>MAX_SEATS){ printf("Invalid number of seats\n");return;}
    if(bus_cnt>=MAX_BUSES){printf("Bus limit reached\n");return;}
    bus temp;temp.bus_id = 1;
    for(int i =0;i<bus_cnt;i++)
        if(buses[i].bus_id>=temp.bus_id)temp.bus_id = buses[i].bus_id+1;
    strcpy(temp.bus_route,s);
    temp.total_seats = tsi;
    for(int i =0;i<tsi;i++)temp.aval_seats[i] =1;
    buses[bus_cnt++] = temp;save_data();
    printf("Bus Added Successfully.\n");
    printf("Bus ID: %lld\n",temp.bus_id);
}
