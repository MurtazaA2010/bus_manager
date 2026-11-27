#include "bus.h"
bus buses[MAX_BUSES];
passanger tickets[MAX_TICKETS];
int bus_cnt = 0;
int ticket_count = 0;
void save_data(){
    cJSON *bus_data = cJSON_CreateArray();
    cJSON *ticket_data = cJSON_CreateArray();
    for(int i =0;i<bus_cnt;i++){
        cJSON *b = cJSON_CreateObject();
        cJSON_AddNumberToObject(b,"bus_id",buses[i].bus_id);
        cJSON_AddStringToObject(b,"bus_route",buses[i].bus_route);
        cJSON_AddNumberToObject(b,"total_seats",buses[i].total_seats);
        cJSON *seats = cJSON_CreateArray();
        for(int j =0;j<buses[i].total_seats;j++){
            cJSON_AddItemToArray(seats,cJSON_CreateBool(buses[i].aval_seats[j]));
        }
        cJSON_AddItemToObject(b,"aval_seats",seats);
        cJSON_AddItemToArray(bus_data,b);
    }
    for(int i =0;i<ticket_count;i++){
        cJSON *t = cJSON_CreateObject();
        cJSON_AddStringToObject(t,"name",tickets[i].name);
        cJSON_AddNumberToObject(t,"ticket_id",tickets[i].tick_id);
        cJSON_AddNumberToObject(t,"seat_no",tickets[i].seat_no);
        cJSON_AddNumberToObject(t,"bus_id",tickets[i].bus_id);
        cJSON_AddItemToArray(ticket_data,t);
    }
    char *bus_out = cJSON_Print(bus_data);
    char *ticket_out = cJSON_Print(ticket_data);
    FILE *bus_file = fopen("buses.json","w");
    if(bus_file){
        fprintf(bus_file,"%s",bus_out);   fclose(bus_file);
    }
    FILE *ticket_file = fopen("tickets.json","w");
    if(ticket_file){
        fprintf(ticket_file,"%s",ticket_out);
        fclose(ticket_file);
    }
    free(bus_out);free(ticket_out);
    cJSON_Delete(bus_data);
    cJSON_Delete(ticket_data);
}
void load_data(){
    FILE *bus_file = fopen("buses.json","r");
    if(bus_file){
        fseek(bus_file,0,SEEK_END);
        long size = ftell(bus_file);
        rewind(bus_file);
        char *data = malloc(size+1);
        fread(data,1,size,bus_file);
        data[size] = '\0';
        fclose(bus_file);
        cJSON *bus_data = cJSON_Parse(data);
        if(bus_data){
            cJSON *b;
            cJSON_ArrayForEach(b,bus_data){
                if(bus_cnt>=MAX_BUSES)break;
                bus *temp = &buses[bus_cnt];
                temp->bus_id = cJSON_GetObjectItem(b,"bus_id")->valuedouble;
                strcpy(temp->bus_route,cJSON_GetObjectItem(b,"bus_route")->valuestring);
                temp->total_seats = cJSON_GetObjectItem(b,"total_seats")->valuedouble;
                cJSON *seats = cJSON_GetObjectItem(b,"aval_seats");
                for(int j =0;j<temp->total_seats;j++){
                    temp->aval_seats[j] = cJSON_IsTrue(cJSON_GetArrayItem(seats,j));
                }bus_cnt++;
            }
            cJSON_Delete(bus_data);
        }free(data);
    }
    FILE *ticket_file = fopen("tickets.json","r");
    if(ticket_file){
        fseek(ticket_file,0,SEEK_END);
        long size = ftell(ticket_file);
        rewind(ticket_file);
        char *data = malloc(size+1);
        fread(data,1,size,ticket_file);
        data[size] = '\0';
        fclose(ticket_file);
        cJSON *ticket_data = cJSON_Parse(data);
        if(ticket_data){
            cJSON *t;
            cJSON_ArrayForEach(t,ticket_data){
                if(ticket_count>=MAX_TICKETS)break;
                passanger *temp = &tickets[ticket_count];
                strcpy(temp->name,cJSON_GetObjectItem(t,"name")->valuestring);
                temp->tick_id = cJSON_GetObjectItem(t,"ticket_id")->valuedouble;
                temp->seat_no = cJSON_GetObjectItem(t,"seat_no")->valuedouble;
                temp->bus_id = cJSON_GetObjectItem(t,"bus_id")->valuedouble;
                ticket_count++;
            }
            cJSON_Delete(ticket_data);
        }
        free(data);
    }
}
int main(){
    load_data();
    while(1){
        printf("1. Add Bus\n");
        printf("2. Show Seats\n");
        printf("3. Buy Ticket\n");
        printf("4. Cancel Ticket\n");
        printf("5. Exit\n");
        ll c;scanf("%lld",&c);
        if(c == 1)add_bus();
        else if(c == 2)show_seats();
        else if(c == 3)buy_Tickets();
        else if(c == 4)cancel_ticket();
        else if(c == 5){save_data();return 0;}
        else printf("Invalid choice\n");
    }
    return 0;
}
