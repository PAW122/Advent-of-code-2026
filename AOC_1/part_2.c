// input - lista liczb
// znajdz 3 najczesciej powtarzajace sie
// pomnóż te liczby na koniec

#include <stdio.h>
#include <stdlib.h>

struct liczby {
    int liczba;
    int count;
};

// pytanie czy może stworzyć zmienna i zwrócić do niej pointer?
int *odczytaj_input(int *lista_size) {
    FILE *plik = fopen("AOC_1/input.txt", "rb");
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
    //TODO check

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
    int j = 1;
    // policz nowe linie (ilość liczb w pliku)
    for(i = 0; i < file_size_bytes; i++) {
        if(input[i] == '\n') {
            j++;
        }
    }

    int *input_numbers = malloc(sizeof(int) * j);

    // policz nowe linie (ilość liczb w pliku)
    int liczba_index = 0;
    int input_numbers_index = 0;
    int c;
    char liczba[3]; // 3 liczby
    for(i = 0; i < file_size_bytes; i++) {
        if(input[i] == '\r') { continue; }
        if(input[i] == '\n') {
            liczba_index = 0;
            // TODO - zapisz do input_numbers
            input_numbers[input_numbers_index] = 0; //zainicjalizuj 0
            for(c = 0; c < sizeof(liczba)/sizeof(liczba[0]); c++) {
                // zamiana '1' '2' '3' na 123
                input_numbers[input_numbers_index] = input_numbers[input_numbers_index] * 10 + (liczba[c] - '0');
            }
            printf("%d\n", input_numbers[input_numbers_index]);
            input_numbers_index++;
            continue;
        }

        liczba[liczba_index] = input[i];
        liczba_index++;
    }

    *lista_size = input_numbers_index;
    return input_numbers;
}

int main() {
    int lista_size;
    int *lista = odczytaj_input(&lista_size);
    //TODO check
    int ilosc_liczb_do_pomnorzenia = 3;

    struct liczby liczby[lista_size];

    int i;
    int lista_count;
    int slot_count = 0; // zapisujemy nowe liczby do kolejnych slotów 

    for(i = 0; i < lista_size; i++) {
        int output = 0;
        for(lista_count = 0; lista_count < slot_count; lista_count++) {
            if(liczby[lista_count].liczba == lista[i]) {
                // liczba z lista jest już w struct
                liczby[lista_count].count = liczby[lista_count].count + 1;
                output = 1;
            }
        }

        // inicjalizujemy wartości structa
        if(output == 0) {
            liczby[slot_count].liczba = lista[i];
            liczby[slot_count].count = 1;
            slot_count++;
        }
    }

    //output
    // for(lista_count = 0; lista_count < slot_count; lista_count++) {
    //     printf("%d | %d\n", liczby[lista_count].liczba, liczby[lista_count].count);
    // }

    // zapisujemy index 3 liczb z najwiekszym count
    int powtarzajace_sie_liczby[ilosc_liczb_do_pomnorzenia]; // bierzemy tylko 3 liczby
    int size_of_p = sizeof(powtarzajace_sie_liczby)/sizeof(powtarzajace_sie_liczby[0]);
    int p_index; //iteracja po liście
    int p_slot = 0; // trackowanie wolnego slota
    for(lista_count = 0; lista_count < slot_count; lista_count++) {

        // wpisujemy po kolei tyle liczb ile jest slotów bo nie ma do czego porównać
        if(p_slot < size_of_p) {
            powtarzajace_sie_liczby[p_slot] = lista_count; // zapisz index
            p_slot++;
        } else {
            // iteracja po p
            int loop_output = 0;
            int ass_index = -1;
            int min_count = liczby[lista_count].count;
            for(p_index = 0; p_index < size_of_p; p_index++) {
                if(liczby[powtarzajace_sie_liczby[p_index]].count > min_count) { // dla zadania 2 zmieniamy `<` na `>`
                    min_count = liczby[powtarzajace_sie_liczby[p_index]].count;
                    ass_index = p_index;
                }
            }
            if(loop_output == 0 && ass_index != -1) {
                powtarzajace_sie_liczby[ass_index] = lista_count;
            }
        }
    }

    int output = 1;
    for(lista_count = 0; lista_count < size_of_p; lista_count++) {
        output = output * liczby[powtarzajace_sie_liczby[lista_count]].liczba;
        // printf("%d | %d\n", liczby[powtarzajace_sie_liczby[lista_count]].liczba,  liczby[powtarzajace_sie_liczby[lista_count]].count);
    }

    printf("Output: %d", output);

    return 0;
}