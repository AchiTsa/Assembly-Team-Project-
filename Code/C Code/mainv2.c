/*
 * main.c
 *
 *  Created on: 14.06.2020
 *      Author: achil
 *
 *      Main Methode Mit args machen
 *      clearZeros soll pointer zurückgeben auf text
 *      XTEA paarweise noch funktional machen
 *      xtea mit pcks einen 8er buffer mit 0x8 hinzufügen falls mod==0
 *
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

int delta = 2654435769;
//int key[4] = { 0xabcd, 0x9362, 0x1648, 0xf507 };
int key[4] = { 666666666, 777777777, 888888888, 999999999 };
void XTEA_ENCRYPT_BLOCK(int v[2], int key[4]) { //eingabeparameter+ attribute sollten uint32_t sein
	int s = 0;
	for (int i = 0; i < 64; i++) {
		v[0] = v[0] + ((((v[1] << 4) ^ (v[1] >> 5)) + v[1]) ^ (s + key[s & 3]));
		s = s + delta;
		v[1] = v[1]
				+ ((((v[0] << 4) ^ (v[0] >> 5)) + v[0])
						^ (s + key[(s >> 11) & 3]));
	}
	return;

}

void XTEA_DECRYPT_BLOCK(int v[2], int key[4]) { //eingabeparameter+ attribute sollten uint32_t sein
	int s = delta * 64;
	for (int i = 0; i < 64; i++) {
		v[1] = v[1]
				- ((((v[0] << 4) ^ (v[0] >> 5)) + v[0])
						^ (s + key[(s >> 11) & 3]));
		s = s - delta;
		v[0] = v[0] - ((((v[1] << 4) ^ (v[1] >> 5)) + v[1]) ^ (s + key[s & 3]));
	}
	return;
}

int clear(char arr[], int size) { // Arraygröße so verändern dass padding entfernt wird bei padding mit pcks
	if (arr[size - 1] == 1) {
		size = size - 1;

	} else if (arr[size - 2] == 2 && arr[size - 1] == 2) {
		size = size - 2;

	} else if (arr[size - 3] == 3 && arr[size - 2] == 3 && arr[size - 1] == 3) {
		size = size - 3;

	} else if (arr[size - 4] == 4 && arr[size - 3] == 4 && arr[size - 2] == 4
			&& arr[size - 1] == 4) {
		size = size - 4;

	} else if (arr[size - 5] == 5 && arr[size - 4] == 5 && arr[size - 3] == 5
			&& arr[size - 2] == 5 && arr[size - 1] == 5) {
		size = size - 5;

	} else if (arr[size - 6] == 6 && arr[size - 5] == 6 && arr[size - 4] == 6
			&& arr[size - 3] == 6 && arr[size - 2] == 6 && arr[size - 1] == 6) {
		size = size - 6;

	} else if (arr[size - 7] == 7 && arr[size - 6] == 7 && arr[size - 5] == 7
			&& arr[size - 4] == 7 && arr[size - 3] == 7 && arr[size - 2] == 7
			&& arr[size - 1] == 7) {
		size = size - 7;
	} else if (arr[size - 8] == 8 && arr[size - 7] == 8 && arr[size - 6] == 8
			&& arr[size - 5] == 8 && arr[size - 4] == 8 && arr[size - 3] == 8
			&& arr[size - 2] == 8 && arr[size - 1] == 8) {
		size = size - 8;
	}
	return size;
}

int clearZeros(char buffer[]) { // Arraygröße so verändern dass padding entfernt wird bei padding mit 0
	int counter = 0;
	for (int x = 0; x < 8; x++) {
		if (buffer[x] == 0)
			counter++;
	}
	return counter;
}

void XTEA__ARR__WITH__ZEROS(bool encrypt, FILE *filepointer, int arrLength,
		char *arr) {
	if (arrLength == 0) {
		return;
	}
	int mod = arrLength % 8;
	int givenArrayLength = arrLength; //zwei längen da array gepaddet werden kann
	if (mod != 0 && encrypt) {
		arrLength = arrLength + (8 - mod); //arraylänge ist jetzt %8=0
	}
	char text[arrLength];
	char buffer[8];
	int counter = 0; //zählt bei array text mit
	for (int i = 0; i < givenArrayLength; i++) { //einlesen des arrays
		text[i] = arr[i];
	}

	for (int i = 0; i < arrLength / 8; i++) { //iterieren durch alle blöcke des text arrays
//		for (int x = 0; x < 8; x++) { nicht notwendig
//			buffer[x] = 0;
//		}
		for (int x = 0; x < 8; x++) { //8 chars werden in den buffer zum verschlüsseln geladen
			buffer[x] = text[counter];
			counter++;
		}
		if (encrypt && i + 1 == arrLength / 8
				&& givenArrayLength != arrLength) { //beim verschlüsseln muss bei dem letzten block eventuell gepaddet werden
			for (int x = 8 - (arrLength - givenArrayLength); x < 8; x++) {
				buffer[x] = 0;
			}
		}

		if (encrypt && i == 0) { //zur übersichtlichkeit
			printf("Start encryption %d");
			printf("\n");
		} else if (i == 0) {
			printf("Start decryption %d");
			printf("\n");
		}
		if (encrypt) { // verschlüsselung eines blocks und casten zu int weil 4 chars= 1 integer
			XTEA_ENCRYPT_BLOCK((int) buffer, key);
		} else {

			XTEA_DECRYPT_BLOCK((int) buffer, key);
		}
		if (encrypt == false && (i + 1 == arrLength / 8)) { //beim letzen durchlauf eventuell padding entfernen und ggf größe des arrays künstlich verkleinern
			int patNumbers = clearZeros(buffer);
			counter = counter - 8;
			for (int y = 0; y < 8 - patNumbers; y++) { //zurückschreiben der werte in textarray
				text[counter] = buffer[y];
				counter++;
			}
			arrLength = arrLength - patNumbers;
		} else { //zurückschreiben der werte in textarray
			counter = counter - 8;
			for (int y = 0; y < 8; y++) {
				text[counter] = buffer[y];
				counter++;
			}
		}
	}
	fseek(filepointer, 0, SEEK_SET);
	fwrite(text, 1, arrLength, filepointer); //text array wird komplett zurück in einen neuen file solution geschrieben

	if (encrypt) {
		printf("File is encrypted %d");
		printf("\n");
	} else {
		printf("File is decrypted %d");
		printf("\n");
	}

	fclose(filepointer); //Schließen des Filepointers wichtig in c
}
void XTEA__ARR__WITH__PKCS(bool encrypt, FILE *filepointer, int arrLength,
		char *arr) {
	if (arrLength == 0) {
		return;
	}
	int mod = arrLength % 8;
	int givenArrayLength = arrLength; //zwei längen da array gepaddet werden kann
	if (mod != 0 && encrypt) {
		arrLength = arrLength + (8 - mod); //arraylänge ist jetzt %8=0
	} else if (mod == 0 && encrypt) {
		arrLength = arrLength + 8;
	}
	char text[arrLength];
	char buffer[8];
	int counter = 0; //zählt bei array text mit
	for (int i = 0; i < givenArrayLength; i++) { //einlesen des arrays
		text[i] = arr[i];
	}

	for (int i = 0; i < arrLength / 8; i++) { //iterieren durch alle blöcke des text arrays
//		for (int x = 0; x < 8; x++) {
//			buffer[x] = 0;
//		}
		for (int x = 0; x < 8; x++) { //8 chars werden in den buffer zum verschlüsseln geladen
			buffer[x] = text[counter];
			counter++;
		}
		if (encrypt && i + 1 == arrLength / 8
				&& givenArrayLength != arrLength) { //beim verschlüsseln muss bei dem letzten block eventuell gepaddet werden
			for (int x = 8 - (arrLength - givenArrayLength); x < 8; x++) {
				buffer[x] = arrLength - givenArrayLength;
			}
		} else if (encrypt && i + 1 == arrLength / 8
				&& givenArrayLength == arrLength) {
			for (int x = 0; x < 8; x++) {
				buffer[x] = 8;
			}
		}

		if (encrypt && i == 0) { //zur übersichtlichkeit
			printf("Start encryption %d");
			printf("\n");
		} else if (i == 0) {
			printf("Start decryption %d");
			printf("\n");
		}
		if (encrypt) { // verschlüsselung eines blocks und casten zu int weil 4 chars= 1 integer
			XTEA_ENCRYPT_BLOCK((int) buffer, key);
		} else {

			XTEA_DECRYPT_BLOCK((int) buffer, key);
		}
		if (encrypt == false && (i + 1 == arrLength / 8)) { //beim letzen durchlauf eventuell padding entfernen und ggf größe des arrays künstlich verkleinern
			int patNumbers = clear(buffer, 8);
			counter = counter - 8;
			for (int y = 0; y < patNumbers; y++) { //zurückschreiben der werte in textarray
				text[counter] = buffer[y];
				counter++;
			}
			arrLength = arrLength - (8 - patNumbers);
		} else { //zurückschreiben der werte in textarray
			counter = counter - 8;
			for (int y = 0; y < 8; y++) {
				text[counter] = buffer[y];
				counter++;
			}
		}
	}
	fseek(filepointer, 0, SEEK_SET);
	fwrite(text, 1, arrLength, filepointer); //text array wird komplett zurück in einen neuen file solution geschrieben

	if (encrypt) {
		printf("File is encrypted %d");
		printf("\n");
	} else {
		printf("File is decrypted %d");
		printf("\n");
	}

	fclose(filepointer); //Schließen des Filepointers wichtig in c
}

void XTEA__FILE_INPLACE(bool encrypt, FILE *filepointer) { //8 byte blockweise verarbeiten //funktioniert nicht mit "\n" weil es doppelt gezählt wird
	if (filepointer == NULL) { // filepointer ist r+ deshalb ist er null falls der part nicht existiert
		printf("File does not exist please retry %d");
		printf("\n");
		return;
	}
	int posFP = ftell(filepointer);
	char buffer[8];
	int size;
	int fileSize;

	fseek(filepointer, 0, SEEK_END); // ans ende des files springen
	size = ftell(filepointer); // position des filepointers bestimmen
	if (size == 0)
		return;
	fseek(filepointer, 0, SEEK_SET); //filepointer wieder an anfang setzen
	fileSize = size; //zwei längen da array gepaddet werden kann

	int mod = size % 8;
	if (mod != 0 && encrypt) {
		size = size + (8 - mod); //arraylänge ist jetzt %8=0
	}

	for (int i = 0; i < size / 8; i++) { //iterieren über file
		for (int x = 0; x < 8; x++) {
			buffer[x] = 0;
		} //sizeof(char)
		posFP = ftell(filepointer);
		fseek(filepointer, posFP, SEEK_SET);
		fread(buffer, 1, 8, filepointer); // einlesen der ersten 8 chars in buffer
		posFP = ftell(filepointer);
		fseek(filepointer, posFP, SEEK_SET);
		if (encrypt && i + 1 == size / 8 && fileSize != size) { //padding mit 0 bei letzem block
			for (int x = 8 - (size - fileSize); x < 8; x++) {
				buffer[x] = 0;
			}
		}
		if (encrypt && i == 0) { //zur übersichtlichkeit
			printf("Start encryption %d");
			printf("\n");
		} else if (i == 0) {
			printf("Start decryption %d");
			printf("\n");
		}

		if (encrypt) { // verschlüsselung des blocks und casten zu int weil 4 chars= 1 integer
			XTEA_ENCRYPT_BLOCK((int) buffer, key);
		} else {

			XTEA_DECRYPT_BLOCK((int) buffer, key);
		}
		if (i + 1 == size / 8 && encrypt) {
			int pos = (8 - (size - fileSize));
			fseek(filepointer, -pos, SEEK_CUR); //filepointer an die stelle zurück bringen wo man begonnen hat zu lesen beim letzen mal nicht zwingend -8
		} else {
			fseek(filepointer, -8, SEEK_CUR); //filepointer an die stelle zurück bringen wo man begonnen hat zu lesen

		}
		posFP = ftell(filepointer);
		fseek(filepointer, posFP, SEEK_SET);
		if (encrypt == false && (i + 1 == size / 8)) { //beim letzen durchlauf eventuell padding entfernen und ggf anzahl der zurückgeschriebenen chars künstlich verkleinern
			int patNumbers = clearZeros(buffer);
			fwrite(buffer, sizeof(char), 8 - patNumbers, filepointer);
			posFP = ftell(filepointer);
			fseek(filepointer, posFP, SEEK_SET);
		} else {
			fwrite(buffer, sizeof(char), 8, filepointer); //zurückschreiben der 8 chars in file
			posFP = ftell(filepointer);
			fseek(filepointer, posFP, SEEK_SET);
		}

	}
	if (encrypt) {
		printf("File is encrypted %d");
		printf("\n");
	} else {
		printf("File is decrypted %d");
		printf("\n");
	}
	fclose(filepointer); //Schließen des Filepointers wichtig in c

}
void XTEA__OUTPLACE__WITHZEROS(bool encrypt, FILE *filepointer) { //alles speichern in array und dann verarbeiten und am schluss alles zurückschreiben mit padding  0
	if (filepointer == NULL) { // filepointer ist r+ deshalb ist er null falls der part nicht existiert
		printf("File does not exist please retry %d");
		printf("\n");
		return;
	}
	fseek(filepointer, 0, SEEK_END); // ans ende des files springen
	int size = ftell(filepointer); // position des filepointers bestimmen
	if (size == 0)
		return;
	int filesize = size; //zwei längen da array gepaddet werden kann
	fseek(filepointer, 0, SEEK_SET); //filepointer wieder an anfang setzen
	int mod = size % 8;
	if (mod != 0 && encrypt) {
		size = size + (8 - mod); //arraylänge ist jetzt %8=0
	}
	char text[size];
	char buffer[8];
	int counter = 0;
//	for (int x = 0; x < size; x++) {
//		text[x] = 0;
//	}
	fread(text, 1, size, filepointer); //einlesen des kompletten files in text array
	for (int i = 0; i < size / 8; i++) { //iterieren über alle blöcke des text files
//		for (int x = 0; x < 8; x++) {
//			buffer[x] = 0;
//		}
		for (int x = 0; x < 8; x++) { //8 chars werden in den buffer zum verschlüsseln geladen
			buffer[x] = text[counter];
			counter++;
		}
		if (encrypt && i + 1 == size / 8 && filesize != size) { //beim verschlüsseln muss bei dem letzten block eventuell gepaddet werden
			for (int x = 8 - (size - filesize); x < 8; x++) {
				buffer[x] = 0;
			}
		}

		if (encrypt && i == 0) { //zur übersichtlichkeit
			printf("Start encryption %d");
			printf("\n");
		} else if (i == 0) {
			printf("Start decryption %d");
			printf("\n");
		}
		if (encrypt) { // verschlüsselung eines blocks und casten zu int weil 4 chars= 1 integer
			XTEA_ENCRYPT_BLOCK((int) buffer, key);
		} else {

			XTEA_DECRYPT_BLOCK((int) buffer, key);
		}

		if (encrypt == false && (i + 1 == size / 8)) { //beim letzen durchlauf eventuell padding entfernen und ggf größe des arrays künstlich verkleinern
			int patNumbers = clearZeros(buffer);

			counter = counter - 8;
			for (int y = 0; y < 8 - patNumbers; y++) { //zurückschreiben der restlichen chars
				text[counter] = buffer[y];
				counter++;
			}
			size = size - patNumbers;
		} else { //zurückschreiben der 8 chars
			counter = counter - 8;
			for (int y = 0; y < 8; y++) {
				text[counter] = buffer[y];
				counter++;
			}
		}
	}
	FILE *filepointer1; //es wird ein file erzeugt in das das ergebnis geschrieben wird.

	if (encrypt) {
		filepointer1 = fopen("C:\\Users\\achil\\Documents\\abc\\encrypted1.txt",
				"w+");
	} else {
		filepointer1 = fopen("C:\\Users\\achil\\Documents\\abc\\decrypted1.txt",
				"w+");
	}

	fseek(filepointer1, 0, SEEK_SET); //text array wird komplett zurück in einen neuen file geschrieben
	fwrite(text, 1, size, filepointer1);
	if (encrypt) {
		printf("File is encrypted %d");
		printf("\n");
	} else {
		printf("File is decrypted %d");
		printf("\n");
	}

	fclose(filepointer);
	fclose(filepointer1); //Schließen beider Filepointers wichtig in c

}

void XTEA__OUTPLACE__WITHPKCS(bool encrypt, FILE *filepointer) { //alles speichern in array und dann verarbeiten und am schluss alles zurückschreiben mit padding  PKCS#7.
	if (filepointer == NULL) { // filepointer ist r+ deshalb ist er null falls der part nicht existiert
		printf("File does not exist please retry %d");
		printf("\n");
		return;
	}
	fseek(filepointer, 0, SEEK_END); // ans ende des files springen
	int size = ftell(filepointer); // position des filepointers bestimmen
	if (size == 0)
		return;
	int filesize = size; //zwei längen da array gepaddet werden kann
	fseek(filepointer, 0, SEEK_SET); //filepointer wieder an anfang setzen
	int mod = size % 8;
	if (mod != 0 && encrypt) {
		size = size + (8 - mod); //arraylänge ist jetzt %8=0
	}
	char text[size];
	char buffer[8];
	int counter = 0;
//	for (int x = 0; x < size; x++) {
//		text[x] = 0;
//	}
	fread(text, 1, size, filepointer); //einlesen des kompletten files in text array

	for (int i = 0; i < size / 8; i++) { //iterieren über alle blöcke des text files
//		for (int x = 0; x < 8; x++) {
//			buffer[x] = 0;
//		}
		for (int x = 0; x < 8; x++) { //8 chars werden in den buffer zum verschlüsseln geladen
			buffer[x] = text[counter];
			counter++;
		}

		if (encrypt && i + 1 == size / 8 && filesize != size) { //beim verschlüsseln muss bei dem letzten block eventuell gepaddet werden
			for (int x = 8 - (size - filesize); x < 8; x++) {
				buffer[x] = size - filesize;
			}
		} else if (encrypt && i + 1 == size / 8 && filesize == size) {
			for (int x = 8; x < 8; x++) {
				buffer[x] = 8;
			}
		}

		if (encrypt && i == 0) { //zur übersichtlichkeit
			printf("Start encryption %d");
			printf("\n");
		} else if (i == 0) {
			printf("Start decryption %d");
			printf("\n");
		}
		if (encrypt) { // verschlüsselung eines blocks und casten zu int weil 4 chars= 1 integer
			XTEA_ENCRYPT_BLOCK((int) buffer, key);
		} else {

			XTEA_DECRYPT_BLOCK((int) buffer, key);
		}
		counter = counter - 8; //counter auf ursprüngliche position
		for (int y = 0; y < 8; y++) { //zurückschreiben der 8 chars
			text[counter] = buffer[y];
			counter++;
		}
	}
	FILE *filepointer1; //es wird ein file erzeugt in das das ergebnis geschrieben wird.
	if (encrypt) {
		filepointer1 = fopen("C:\\Users\\achil\\Documents\\abc\\encrypted1.txt",
				"w+");
	} else {
		filepointer1 = fopen("C:\\Users\\achil\\Documents\\abc\\decrypted1.txt",
				"w+");
	}
	if (encrypt == false) { //beim letzen durchlauf eventuell padding entfernen und ggf größe des arrays künstlich verkleinern
//		int patNumbers = clear(text, size);
		size = clear(text, size);
	}
	fseek(filepointer1, 0, SEEK_SET);
	fwrite(text, 1, size, filepointer1); //text array wird komplett zurück in einen neuen file geschrieben
	if (encrypt) {
		printf("File is encrypted %d");
		printf("\n");
	} else {
		printf("File is decrypted %d");
		printf("\n");
	}

	fclose(filepointer);
	fclose(filepointer1); //Schließen beider Filepointers wichtig in c

}
int TestMain(int argc, char **argv) {
//	FILE *filepointer1;
//	filepointer1 = fopen("C:\\Users\\achil\\Documents\\abc\\text.txt",
//				"r+");
//	XTEA__OUTPLACE__WITHPKCS(true, filepointer1);
//	fclose(filepointer1);
//	FILE *filepointer2;
//	filepointer2 = fopen("C:\\Users\\achil\\Documents\\abc\\encrypted1.txt",
//					"r+");
//	XTEA__OUTPLACE__WITHPKCS(false, filepointer2);

//	XTEA__FILE_INPLACE(true, filepointer1);
//	filepointer1 = fopen("C:\\Users\\achil\\Documents\\abc\\text.txt",
//					"r+");
//	XTEA__FILE_INPLACE(false, filepointer1);

//	char arr12[10];
//	arr12[0] = 'a';
//	arr12[1] = 'b';
//	arr12[2] = 'c';
//	arr12[3] = 'd';
//	arr12[4] = 'e';
//	arr12[5] = 'f';
//	arr12[6] = 'g';
//	arr12[7] = 'h';
//	arr12[8] = 'i';
//	arr12[9] = 'j';
//	FILE *filepointer1;
//	filepointer1 = fopen("C:\\Users\\achil\\Documents\\abc\\encrypted.txt",
//			"w+");
//	fseek(filepointer1, 0, SEEK_SET);
//	fwrite(arr1, 1, 10, filepointer1);
//	XTEA__OUTPLACE__WITHPKCS(true, filepointer1);
//	fclose(filepointer1);
//	char arr12[16];
//	arr12[0] = (char) 114;
//	arr12[1] = (char) -52;
//	arr12[2] = (char) 127;
//	arr12[3] = (char) 96;
//	arr12[4] = (char) -5;
//	arr12[5] = (char) -3;
//	arr12[6] = (char) -90;
//	arr12[7] = (char) -48;
//	arr[8] = (char) 120;
//	arr[9] = (char) 35;
//	arr[10] = (char) 54;
//	arr[11] = (char) 124;
//	arr[12] = (char) 38;
//	arr[13] = (char) -70;
//	arr[14] = (char) -101;
//	arr[15] = (char) -78;
//	filepointer1 = fopen("C:\\Users\\achil\\Documents\\abc\\decrypted.txt",
//			"w+");
//	fseek(filepointer1, 0, SEEK_SET);
//	fwrite(arr, 1, 16, filepointer1);
//	XTEA__OUTPLACE__WITHPKCS(false, filepointer1);
//	fclose(filepointer1);
//	char arr[16];
//	arr[0] = (char) 114;
//	arr[1] = (char) -52;
//	arr[2] = (char) 127;
//	arr[3] = (char) 96;
//	arr[4] = (char) -5;
//	arr[5] = (char) -3;
//	arr[6] = (char) -90;
//	arr[7] = (char) -48;
//	arr[8] = (char) 120;
//	arr[9] = (char) 35;
//	arr[10] = (char) 54;
//	arr[11] = (char) 124;
//	arr[12] = (char) 38;
//	arr[13] = (char) -70;
//	arr[14] = (char) -101;
//	arr[15] = (char) -78;
//	arr[8] = (char) 69;
//	arr[9] = (char) 37;
//	arr[10] = (char) -95;
//	arr[11] = (char) -4;
//	arr[12] = (char) 11;
//	arr[13] = (char) 127;
//	arr[14] = (char) -113;
//	arr[15] = (char) -74;
	char **arr1[5];
	arr1[0] = "abc";
	arr1[1] = "f";
	arr1[2] = "C:\\Users\\achil\\Documents\\abc\\encrypted1.txt";
	arr1[3] = "d";
	arr1[4] = "p";
	x(5, arr1);

	return 0;
}
int main(int argc, char **argv) {
	if (argc < 2) {
		printf("\n");
		printf("Too less input! Must be minimum two! %d");
		printf("\n");
		return 0;
	}
	if (argv[1] == "-h" || argv[1] == "--help") {
		printf("\n");
		printf("-h or --help for help");
		printf("\n");
		printf(
				"a (for array), *path of array*, e/d(for encrypt/for decrypt), z/p(for ZeroPatting/for PCKS Patting),*length of array*");
		printf("\n");
		printf(
				"f (for file), *path of file*, e/d(for encrypt/for decrypt), z/p(for ZeroPatting/for PCKS Patting)");
		printf("\n");
		return 0;
	}
	bool encrypt = false;
	if (argc > 2) {
		FILE *filepointer;
		if (argv[1] == "f") {
			filepointer = fopen(argv[2], "r+");
			if (argv[3] == "e") {
				encrypt = true;
			} else if (argv[3] == "d") {
				encrypt = false;
			} else {
				printf("Wrong Input only e or d allowed \n");
			}
			if (argv[4] == "z") {
				XTEA__OUTPLACE__WITHZEROS(encrypt, filepointer);

			} else if (argv[4] == "p") {
				XTEA__OUTPLACE__WITHPKCS(encrypt, filepointer);
			} else {
				printf("Wrong Input only z or p allowed \n");
			}
			return 0;
		}

		else if (argv[1] != "a"){
			printf("Wrong Input only f or a allowed \n");
		}

		if (argv[1] == "a") {
			filepointer = fopen(
					"C:\\Users\\achil\\Documents\\abc\\solution.txt", "w+"); //to create new file
			if (argv[3] == "e") {
				encrypt = true;
			} else if (argv[3] == "d") {
				encrypt = false;
			} else {
				printf("Wrong Input only e or d allowed \n");
			}
			char *length = argv[5];
			int len = atoi(length);
			if (argv[4] == "z") {
				XTEA__ARR__WITH__ZEROS(encrypt, filepointer, len, argv[2]);

			} else if (argv[4] == "p") {
				XTEA__ARR__WITH__PKCS(encrypt, filepointer, len, argv[2]);
			} else {
				printf("Wrong Input only z or p allowed \n");
			}
		} else {
			printf("Wrong Input only f or a allowed \n");
		}
	}
	return 0;

}
