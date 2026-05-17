// Embedded sensor data parser

#include<stdio.h>
#include<string.h>
#include<stdlib.h>


// declaring struct variable
typedef struct {
    int temperature;
    int depth;
    int salinity;
    int humidity;
    int roll;
    int pitch;
    int yaw;
}sensordata;
sensordata sensor;

//Packet-frame validator)
int validate_frame(char *frame)
{
    int len = strlen(frame);
    if(len > 0 && frame[0]=='$' && frame[len-1]=='#')
        return 1;
    else
        return 0;
}

// Payload generator
void strip_marker(char *frame, char *payload)
{
    int len = strlen(frame);
    int j = 0;
    for(int i = 1; i<=len-2; i++) // here the condition len-2 is used to strip the last two characters as '#' and the null character presented in our frame and we set i =1 to eleiminate $
        payload[j++] = frame[i];
        payload[j] = '\0';
}

// Field splitter
int split_fields(char *payload, char fields[][50])
{
    int field_index = 0;
    int char_index = 0;
    int len = strlen(payload);

    for(int i = 0; i<= len-1; i++)
    {
        if(payload[i] != ';')
        {
            fields[field_index][char_index++] = payload[i];
        }
        else
        {
            fields[field_index][char_index] = '\0';
            field_index++;
            char_index = 0; //
        }
    }
    printf("Debug: field_index = %d\n", field_index); // This line is used for check whether the memory is safe
    return (field_index+1);
}

// Key Value Seperator
int field_key_value(char *field, char *key, char *value)
{
    int i = 0, j = 0;

    // Extract key
    while (field[i] != ':' && field[i] != '\0') {
        key[j++] = field[i++];
    }
    key[j] = '\0';

    if (field[i] != ':')
    return 0;
    i++;    // skip ':'

    j = 0;

    // Extract value
    while (field[i] != '\0') {
        value[j++] = field[i++];
    }
    value[j] = '\0';
}

void update_sensor_data(sensordata *data, char *key, char *value)
{
    int val = atoi(value); // Converts value of string type into integer type.
    if(strcmp(key, "temp")==0)
    {
        data->temperature = val;
    }
    else if(strcmp(key, "depth")==0)
    {
        data->depth = val;
    }
    else if(strcmp(key, "sal")==0)
    {
        data->salinity = val;
    }
    else if(strcmp(key, "hum")==0)
    {
        data->humidity = val;
    }
    else if(strcmp(key, "roll")==0)
    {
        data->roll = val;
    }
    else if(strcmp(key, "pitch")==0)
    {
        data->pitch = val;
    }
    else if(strcmp(key, "yaw")==0)
    {
        data->yaw = val;
    }
}

void print_sensor_data(sensordata *data)
{
    printf("/*------Stored Data -----*/\n");
    printf("Temperature:%d\n",sensor.temperature);
    printf("Depth:%d\n",sensor.depth);
    printf("Humidity:%d\n",sensor.humidity);
    printf("Salinity:%d\n",sensor.salinity);
    printf("Roll:%d\n",sensor.roll);
    printf("Pitch:%d\n",sensor.pitch);
    printf("Yaw:%d\n",sensor.yaw);
}

// Main function
int main()
{
char frame[100];
char payload[100];
printf("Enter the Data packet: ");
fgets(frame, sizeof(frame), stdin); // reads the input from keyboard through stdin and writes into frame buffer not exceeding the sizeof(frame) to prevent overflow
char fields[50][50];
char key[20], value[20]; //output buffers filled during function call

// new line terminator
int ln = strlen(frame);
if(frame[ln-1] == '\n')
{
    frame[ln-1] = '\0';
}

if(validate_frame(frame))
    {
        strip_marker(frame, payload);
        printf("Your Input is valid\n");
        printf("Payload: %s\n", payload);
        int field_count=split_fields(payload, fields);
        printf("The nummber of fields present: %d\n", field_count);
        /*sensordata sensor = {0};*/

        for (int i = 0; i < field_count; i++) 
        {
            field_key_value(fields[i], key, value);
            /*printf("Key: %s, Value: %s\n", key, value);*/
            update_sensor_data(&sensor, key, value);
        }
        print_sensor_data(&sensor);
    }
else
    printf("The Data Packet is Invalid");

return 0;
}