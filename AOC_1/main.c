// input - lista liczb
// znajdz 3 najczesciej powtarzajace sie
// pomnóż te liczby na koniec

#include <stdio.h>

struct liczby {
    int liczba;
    int count;
};

int main() {
    int lista[] = {57,57,55,57,76,78,57,45,43,78,43,76,43,78,57,45,57,76,43,43,76};
    int ilosc_liczb_do_pomnorzenia = 3;

    int lista_size = sizeof(lista)/sizeof(lista[0]);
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
                if(liczby[powtarzajace_sie_liczby[p_index]].count < min_count) {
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