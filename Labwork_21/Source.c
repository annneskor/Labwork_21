//#include <stdio.h>
//#include <locale.h>
//#include <string.h>
//
//#define SIZE 5
//
//typedef struct Flight {
//	char number[10]; // номер авиарейса
//	int dep_h, dep_m; // время вылета
//	int arr_h, arr_m; // время прилета
//	char dest[30]; // Направление 
//	char plane[20]; // марка самолета
//	double distance; //	расстояние
//} flight_t;
//
//flight_t flights[SIZE];
//int count = 0;
//
//void print_ticket(flight_t f);
//void print_array(flight_t *arr, int size);
//void fill_array(flight_t *arr, int size);
//
//
//int main() {
//	setlocale(LC_ALL, "");
//
//	return 0;
//}
//
//
//void print_ticket(flight_t f) {
//	printf("| %s | %02d:%02d | %02d:%02d | %s | %s | %.0f |", f.number, f.dep_h, f.dep_m, f.arr_h, f.arr_m, f.dest, f.plane, f.distance);
//}
//
//void print_array(flight_t *arr, int size) {
//	for (int i = 0; i < size; i++) {
//		print_ticket(arr[i]);
//	}
//}
//
//void fill_array(flight_t* arr, int size) {
//	for (int i = 0; i < size; i++) {
//
//	}
//}
//
//	
