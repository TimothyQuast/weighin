#include <time.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    time_t when;
    float weight;
} Record;

void append_record(time_t t, float w) {
    FILE *file = fopen("data.txt", "a");
    fprintf(
        file, 
        "%ld %.6f\n", 
        (long)t, 
        w
    );
    fclose(file);
}

void append_dummy_data() {
    time_t dummy_time = time(NULL) - 20*86400;
    float dummy_weight = 190.0f;
    
    for(int i = 0; i < 20; i++) {
        append_record(dummy_time, dummy_weight);

        dummy_time += 86400;
        dummy_weight -= .142f;
    }
}

Record get_record(
    float low_w, 
    float high_w, 
    time_t low_t,
    time_t high_t,
    Record* records, 
    int num_records
) {

    for(int i = 0; i < num_records; i++) {
        
        if(
            records[i].weight >= low_w &&
            records[i].weight < high_w
            && records[i].when >= low_t 
            && records[i].when < high_t
        ) {
           // printf("%ld %ld %ld\n",
           //     (long)low_t,
           //     (long)high_t,
           //     (long)records[i].when
           // );
            return records[i];
        }

    }

    return (Record){
        .when = 0,
        .weight = -1
    };

}

void graph(char* path) {
    int t, w;
    int file_start_line;
    int is_file_start_found = 0;
    int num_records = 0;
    float sum_weight = 0;
    float mean_weight;
    float max_weight;
    Record records[256];

    time_t now = time(NULL);

    t = 0;

    long temp_long;
    time_t temp_time;
    float temp_value;
    FILE *file = fopen(path, "r");
    while( 
        fscanf(
            file, 
            "%ld %f", 
            &temp_long, &temp_value
        ) == 2
    ) {
        temp_time = (time_t)temp_long;

        if((temp_time > (now - 14*86400))
            && !is_file_start_found) {
            is_file_start_found = 1;
            file_start_line = t;
        }

        if(is_file_start_found) {
            records[
                num_records++
            ] = (Record){
                .when = temp_time,
                .weight = temp_value
            };
            sum_weight += temp_value;
        }

        t++;
    }

    mean_weight = sum_weight / num_records;
    max_weight = (int)(mean_weight + 6);

// ▝ upper right
// ▘ upper left
// ▖ lower left
// ▗ lower right
//
// 42 time steps across 2 weeks
// 3 steps per day, two cols per step
// so each t is 8 hours, each col is 4 hours
//
// 12 weights across 6 lbs 
// 2 steps per pound, 2 rows per step
// 4 rows per pound, each row is .25 lbs
//
//
// steps
//  1. identify index of first record within last
//      2 weeks
//  2. get mean weight from those records
//  3. range for w is mean +-3.
//  4. loop through file records
//  5. print any records in time range at the correct weight

    
    float weight;
    static int one_time_unit = 86400/3;

    for (w = 0; w < 12; w++) {
        weight = max_weight - w;

        if(
            (int)weight % 2 == 0
        ){
            printf("%3d|", (int)weight);
        }
        else{
            printf("   |");
        }

        for (t = 0; t < 42; t++) {
            time_t this_time = (
                now - (41-t)*one_time_unit
            );
            Record temp = get_record(
                weight,
                weight + 1,
                this_time,
                this_time + one_time_unit,
                records,
                num_records
            );

            if(temp.weight > 0){
                if( 
                    temp.weight <= weight + .5
                    && temp.when <= (
                        this_time 
                        + one_time_unit/2
                    )
                ){
                    printf("▖");
                }
                else if( 
                    temp.weight > weight + .5
                    && temp.when <= (
                        this_time 
                        + one_time_unit/2
                    )
                ){
                    printf("▘");
                }
                else if( 
                    temp.weight <= weight+.5
                    && temp.when > (
                        this_time 
                        + one_time_unit/2
                    )
                ){
                    printf("▗");
                }

                else{
                    printf("▝");
                }
            } else{
                if(w<11){
                    printf(" ");
                }
                else{
                    printf("_");
                }

            }

        }

        if(w < 11){
            printf("\n");
        }
    }

    printf("\ndays");

    for (t = 13; t >= 0; t--) {
        printf(" ");
        if(t<10){
            printf(" ");
        }
        printf("%d", t);
    }
    printf("\n");

}

void print(char* path, int window_s) {
    time_t time_now = time(0);
    long temp_long;
    time_t temp_time;
    float temp_value;
    FILE *file = fopen(path, "r");
    char buffer[80];
    while( 
        fscanf(
            file, 
            "%ld %f", 
            &temp_long, &temp_value
        ) == 2
    ) {
        temp_time = (time_t)temp_long;
        struct tm *local = localtime(&temp_time);

        strftime(
            buffer, 
            sizeof(buffer), 
            "%Y-%m-%d %H:%M:%S", local);

        printf("%s -- %.2f\n", 
            buffer,
            temp_value
        );

    }
}

int main(int argc, char* argv[]){
    //append_dummy_data();
    //


    if(strcmp(argv[1], "graph") == 0){
        graph("data.txt");
    }
    else if(strcmp(argv[1], "print") == 0){
        print("data.txt", 14 * 86400);
    }
    else {
        time_t t = time(NULL);
        char *endptr;
        float weight = strtof(argv[1], &endptr);
        append_record(t, weight);

        printf("recorded weight %.2f\n", weight);
    }
    

}
