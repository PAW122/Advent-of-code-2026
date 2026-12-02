#include <stdio.h>
#include <stdlib.h>

char *odczytaj_input(int *lista_size) {
    FILE *plik = fopen("AOC_2/input.txt", "rb");
    if(plik == NULL) {
        perror("Nie udało się otworzyć pliku\n");
        return NULL;
    }

    //skok na koniec pliku
    if(fseek(plik, 0, SEEK_END) != 0) {
        printf("Nie udało się przejść na koniec pliku\n");
        return NULL;
    }

    long file_size_bytes = ftell(plik);

    if(fseek(plik, 0, SEEK_SET) != 0) {
        printf("Nie udało się przejść na początek pliku\n");
        return NULL;
    }

    // alloc buffer
    char *input = malloc(file_size_bytes + 1);
    if(input == NULL) {
        printf("malloc err\n");
        return NULL;
    }

    // load file to buffer
    size_t odczytane = fread(input, 1, file_size_bytes, plik);
    fclose(plik);
    if(odczytane != file_size_bytes) {
        printf("niepoprawny rozmiar pliku\n");
        return NULL;
    }

    int i;
    int j = 0;
    char *program = malloc(file_size_bytes + 1);
    // policz nowe linie (ilość liczb w pliku)
    for(i = 0; i < file_size_bytes; i++) {
        program[j] = input[i];
        j++;
    }

    *lista_size = file_size_bytes/sizeof(char);
    return program;
}

int main(void) {

    int instructions_len;
    char *input = odczytaj_input(&instructions_len);

    if(input == NULL) {
        return 1;
    }

    char order[] = {'r', 'o', 'y', 'g', 'b', 'v'};
    int order_size = sizeof(order) / sizeof(order[0]);
    int count[6] = {0};

    for(int i = 0; i < instructions_len; i++) {

        for(int j = 0; j < order_size; j++) {

            if(input[i] == order[j]) {
                count[j]++;
                break;
            }
        }
    }

    // zaczyna na r
    int current_position = 0;
    long long output = 0;

    for(int i = 0; i < order_size; i++) {

        int best_color = -1;
        int max_distance = 0;

        // najdalszy dostepny kolor
        for(int j = 0; j < order_size; j++) {

            if(count[j] == 0) {
                continue;
            }

            int distance = (j - current_position + order_size) % order_size;
            if(distance == 0) {
                distance = order_size;
            }

            if(distance > max_distance) {
                max_distance = distance;
                best_color = j;
            }
        }

        if(best_color == -1) {
            break;
        }

        long long distance = max_distance;
        distance += (long long)(count[best_color] - 1) * order_size;
        output += distance;

        current_position = best_color;

        count[best_color] = 0;
    }

    printf("Total steps: %lld\n", output);

    free(input);

    return 0;
}