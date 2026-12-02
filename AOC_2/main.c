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

int main() {
    int instructions_len;
    char *input = odczytaj_input(&instructions_len);
    char order[] = {'r', 'o', 'y', 'g', 'b', 'v'};
    int i;
    int steps = 0;
    int order_index = 0;
    int input_index = 0;

    while(input_index < instructions_len) {

        //jeden krok
        order_index++;

        if(order_index >= sizeof(order)) {
            order_index = 0;
        }

        steps++;

        // printf("Krok %d: %c\n", steps, order[order_index]);

        // check for correct color
        if(input[input_index] == order[order_index]) {
            // printf("Znaleziono %c po %d krokach\n", input[input_index], steps);

            input_index++;
        }
    }

    printf("Total steps: %d\n", steps);

    return 0;
}