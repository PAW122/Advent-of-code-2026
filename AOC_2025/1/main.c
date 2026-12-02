#include <stdio.h>
#include <stdlib.h>

char *odczytaj_input(int *lista_size) {
    FILE *plik = fopen("AOC_2025/1/input.txt", "rb");
    if(plik == NULL) {
        printf("Nie udało się otworzyć pliku\n");
        return NULL;
    }

    if(fseek(plik, 0, SEEK_END) != 0) {
        printf("Nie udało się przejść na koniec pliku\n");
        return NULL;
    }

    long file_size = ftell(plik);
    if(file_size == NULL) {
        printf("Nie udał się odczytać rozmiaru pliku\n");
        return NULL;
    }

    if(fseek(plik, 0, SEEK_SET) != 0) {
        printf("Nie udało się przejść na pocztek pliku\n");
        return NULL
    }

    char *input = malloc(file_size + 1);
    if(input == NULL) {
        printf("malloc fail\n");
        return NULL;
    }

    size_t odczytane = fread(input, 1, file_size, plik);
    fclose(plik);
    if(odczytane != file_size) {
        printf("nie poprawny rozmiar pliku\n");
        return NULL;
    }

    int i;
    int j = 1;
    // policz nowe linie (ilość liczb w pliku)
    for(i = 0; i < file_size_bytes; i++) {
        if(input[i] == '\n') {
            j++;
        }
    }

    // 
    // char *instructions = malloc(sizeof(char) * 3 * j);
    
}

int main(void) {
    int initial_number = 50; //startowa cyfra
    int range_start = 0;
    int range_end = 99;

    int input_size;
    char *input = odczytaj_input(&input_size)
    return 0;
    //input:
    // L > lowe number
    // R > Biger number
    // distance > now many numbers we skip

}