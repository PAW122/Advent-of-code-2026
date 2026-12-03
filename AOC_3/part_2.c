#include <stdio.h>
#include <stdlib.h>

char *odczytauj_input(int *lista_size, int *p_kolumny, int *p_wiersze) {
    *lista_size = 0;
    FILE *plik = fopen("AOC_3/input.txt", "rb");
    if(plik == NULL) {
        return NULL;
    }

    if(fseek(plik, 0, SEEK_END) != 0) {
        return NULL;
    }

    long file_size = ftell(plik);

    if(fseek(plik, 0, SEEK_SET) != 0 ){
        return NULL;
    }

    char *input = malloc(file_size + 1);
    if(input == NULL) {
        return NULL;
    }

    size_t odczytane = fread(input, 1, file_size, plik);
    fclose(plik);
    if(odczytane != file_size) {
        return NULL;
    }

    char *mapa = malloc(sizeof(char) * file_size);

    int i;
    int j = 1; //nowych linii
    int kolumny = 0; // kolumn
    for(i = 0; i < file_size; i++) {
        if(input[i] == '\n') {
            j++;
        } else if(j == 1 && input[i] != '\r') {
            kolumny++;
        }
    }

    int index = 0;
    for(i = 0; i < file_size; i++) {
        if(input[i] == '\n' || input[i] == '\r') {
            continue;
        }
        
        mapa[index] = input[i];
        index++;
    }

    *lista_size = index;
    *p_kolumny = kolumny;
    *p_wiersze = j;
    

    printf("kolumny %d, wiersze %d\n", kolumny, j);
    return mapa;

}

/*
TODO zmiana:
najpier liczymy obecnym get_square() ile jest kwadratów
potem nowa func która:
znajduje 2 # które sa od siebie po skosie
liczymy odległość między nimi
sprawdzamy czy w odpowiednich miejsach sa kolejne w #
mamy kwadrat
jak nie ma kwadratu to sprawdza czy dla tego # nie ma drógiego do pary dalszego # po skosie
i próbuje dla niego. jak nie ma już # po skosie
to idziemy do kolejnego #

*/
int get_square(char *mapa, int size, int kolumny, int wiersze) {

    int znalezione_kwadraty = 0;

    // Przesuwamy punkt startowy
    for(int start = 0; start < size; start++) {

        // Lewy górny narożnik musi być #
        if(mapa[start] != '#') {
            continue;
        }

        int obecna_kolumna = start % kolumny;
        int obecny_wiersz = start / kolumny;

        // Sprawdzamy wszystkie możliwe długości boku
        for(int bok = 1; bok < kolumny; bok++) {

            // Czy kwadrat zmieści się na mapie?
            if(obecna_kolumna + bok >= kolumny ||
               obecny_wiersz + bok >= wiersze) {
                break;
            }

            // Obliczamy indeksy pozostałych narożników
            int prawa_gora = start + bok;
            int lewy_dol = start + bok * kolumny;
            int prawy_dol = lewy_dol + bok;

            // Sprawdzamy wszystkie trzy narożniki
            if(mapa[prawa_gora] == '#' &&
               mapa[lewy_dol] == '#' &&
               mapa[prawy_dol] == '#') {

                znalezione_kwadraty++;

                printf(
                    "Kwadrat %d: start (%d,%d), bok %d\n",
                    znalezione_kwadraty,
                    obecna_kolumna + 1,
                    obecny_wiersz + 1,
                    bok
                );
            }
        }
    }

    return znalezione_kwadraty;
}

int main(void) {

    int size;
    int kolumny;
    int wiersze;

    char *mapa = odczytauj_input(&size, &kolumny, &wiersze);

    if(mapa == NULL) {
        printf("Blad odczytu pliku!\n");
        return 1;
    }

    int kwadraty = get_square(mapa, size, kolumny, wiersze);

    printf("\nZnaleziono %d kwadratow\n", kwadraty);

    free(mapa);

    return 0;
}