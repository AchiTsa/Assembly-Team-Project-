/*
 * main.c
 *
 *  Created on: 14.06.2020
 *      Author: achil
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

int delta = 2654435769;
int key[4] = { 0xABCD, 0xDCBA, 0x1234, 0x4321 };
void XTEA_ENCRYPT_BLOCK(int v[2], int key[4]) { //eingabeparameter+ attribute sollten uint32_t sein
	int s = 0;
	int delta = 2654435769;
	for (int i = 0; i < 64; i++) {
		v[0] = v[0] + ((((v[1] << 4) ^ (v[1] >> 5)) + v[1]) ^ (s + key[s & 3]));
		s = s + delta;
		v[1] = v[1]
				+ ((((v[0] << 4) ^ (v[0] >> 5)) + v[0])
						^ (s + key[(s >> 11) & 3]));
	}
	return;

}
void XTEA_ENCRYPT_BLOCK_TEST(int v[2], int key[4]) { //eingabeparameter+ attribute sollten uint32_t sein
	int s = 0;
	int delta = 2654435769;
	for (int i = 0; i < 64; i++) {
		int p1 = v[0];
		int p2 = v[1];
		int a1 = v[1] << 4;
		int a2 = v[1] >> 5;
		int a3 = a1 ^ a2;
		int a4 = a3 + v[1];
		int a5 = s & 3;
		int a6 = key[a5];
		int a7 = s + a6;
		int a8 = a4 ^ a7;
		int a9 = v[0] + a8;
		v[0] = a9;

		s = s + delta;

		int a11 = v[0] << 4;
		int a12 = v[0] >> 5;
		int a13 = a11 ^ a12;
		int a14 = a13 + v[0];
		int a20 = s >> 11;
		int a15 = a20 & 3;
		int a16 = key[a15];
		int a17 = s + a16;
		int a18 = a14 ^ a17;
		int a19 = v[1] + a18;
		v[1] = a19;
	}
	int p1 = v[0];
	int p2 = v[1];

//		for (int i = 0; i < 64; i++) {
//			v[0] = v[0] + ((((v[1] << 4) ^ (v[1] >> 5)) + v[1]) ^ (s + key[s & 3]));
//			s = s + delta;
//			v[1] = v[1] + ((((v[0] << 4) ^ (v[0] >> 5)) + v[0]) ^ (s + key[(s >> 11) & 3]));
//
//		}

	return;

}
void XTEA_DECRYPT_BLOCK(int v[2], int key[4]) { //eingabeparameter+ attribute sollten uint32_t sein
	int delta = 2654435769;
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
void XTEA_DECRYPT_BLOCK_TEST(int v[2], int key[4]) { //eingabeparameter+ attribute sollten uint32_t sein
	int delta = 2654435769;
	int s = delta * 64;
	for (int i = 0; i < 64; i++) {
		int p1 = v[0];
		int p2 = v[1];

		int a11 = v[0] << 4;
		int a12 = v[0] >> 5;
		int a13 = a11 ^ a12;
		int a14 = a13 + v[0];
		int a20 = s >> 11;
		int a15 = a20 & 3;
		int a16 = key[a15];
		int a17 = s + a16;
		int a18 = a14 ^ a17;
		int a19 = v[1] - a18;
		v[1] = a19;

		s = s - delta;

		int a1 = v[1] << 4;
		int a2 = v[1] >> 5;
		int a3 = a1 ^ a2;
		int a4 = a3 + v[1];
		int a5 = s & 3;
		int a6 = key[a5];
		int a7 = s + a6;
		int a8 = a4 ^ a7;
		int a9 = v[0] - a8;
		v[0] = a9;
	}
	int p1 = v[0];
	int p2 = v[1];
	return;
}
void XTEA(bool encrypt, FILE *filepointer) {

	//r+ for read and write and if it doesnt exist filepointer is null
	if (filepointer == NULL) {
		printf("File does not exist please retry %d");
		printf("\n");
		return;
	}
	char buffer[8];
	int val[2];
	int buffer1[8];

//	for(int i=0; i<4;i++){
//		fread(buffer,1,4,filepointer);
//
//	}
	fseek(filepointer, 0, SEEK_END); // seek to end of file
	int size = ftell(filepointer); // get current file pointer
	fseek(filepointer, 0, SEEK_SET);
	int fillUp;
	bool fill;
	if (size % 8 != 0) {
		fillUp = 8 - (size % 8) + 1;
		size = (size / 8) + 1;
		fill = true;
	} else {
		size = size / 8;
	}
	if (encrypt) {
		for (int i = 0; i < size; i++) {
			fread(buffer, 1, 8, filepointer);
			SPLITfromCharToInt(val, buffer);

			XTEA_ENCRYPT_BLOCK(val, key);

			fseek(filepointer, -8, SEEK_CUR); //ajust the filepointer to write wher u started to read
			concatFromInttoInt(val, buffer1);
			//fwrite(buffer1, 1, 8, filepointer);
			for (int x = 0; x < 8; x++) {
				fprintf(filepointer, "%d", buffer1[x]);
			}
		}
		if (fill) {
			for (int i = 8 - fillUp; i < 8; i++) {
				buffer[i] = (char) fillUp;
			}
			SPLITfromCharToInt(val, buffer); // wenn beim spliten eingefüegte zahl kleiner als a ist dann fehlt führende 0!!!!!abfragen und beim decrypten ergänzen 0x6060606

			XTEA_ENCRYPT_BLOCK(val, key);

			fseek(filepointer, -(8 - fillUp), SEEK_CUR); //ajust the filepointer to write wher u started to read
			concatFromInttoInt(val, buffer1);
			fwrite(buffer1, 1, (8 - fillUp), filepointer);

		}
	} else {
		for (int i = 0; i < size; i++) {
			fread(buffer1, 1, 8, filepointer);
			SPLITfromIntToint(val, buffer1);

			XTEA_ENCRYPT_BLOCK(val, key);

			fseek(filepointer, -8, SEEK_CUR); //ajust the filepointer to write wher u started to read
			concatFromIntToChar(val, buffer);
			fwrite(buffer, 1, 8, filepointer);
		}
		if (fill) {
			for (int i = 8 - fillUp; i < 8; i++) {
				buffer1[i] = fillUp;
			}
			SPLITfromIntToint(val, buffer1); // wenn beim spliten eingefüegte zahl kleiner als a ist dann fehlt führende 0!!!!!abfragen und beim decrypten ergänzen 0x6060606

			XTEA_ENCRYPT_BLOCK(val, key);

			fseek(filepointer, -(8 - fillUp), SEEK_CUR); //ajust the filepointer to write wher u started to read
			concatFromIntToChar(val, buffer);
			fwrite(buffer, 1, (8 - fillUp), filepointer);

		}
	}

}
void XTEA__TEST(bool encrypt, FILE *filepointer) {

	//r+ for read and write and if it doesnt exist filepointer is null
	if (filepointer == NULL) {
		printf("File does not exist please retry %d");
		printf("\n");
		return;
	}
	char buffer[8];
	fseek(filepointer, 0, SEEK_END); // seek to end of file
	int size = ftell(filepointer); // get current file pointer
	fseek(filepointer, 0, SEEK_SET);
	int fillUp;
	bool fill;
	if (size % 8 != 0) {
		fillUp = 8 - (size % 8) + 1;
		size = (size / 8) + 1;
		fill = true;
	} else {
		size = size / 8;
	}
	for (int i = 0; i < size; i++) {
		fread(buffer, 1, 8, filepointer);
		if (encrypt) {
			XTEA_ENCRYPT_BLOCK((int) buffer, key);
		} else {
			XTEA_DECRYPT_BLOCK((int) buffer, key);
		}
		fseek(filepointer, -8, SEEK_CUR); //ajust the filepointer to write wher u started to read
		fwrite(buffer, 1, 8, filepointer);
	}
//	if (fill) {
//		for (int i = 8 - fillUp; i < 8; i++) {
//			buffer[i] = (char) fillUp;
//			// wenn beim spliten eingefüegte zahl kleiner als a ist dann fehlt führende 0!!!!!abfragen und beim decrypten ergänzen 0x6060606
//
//			XTEA_ENCRYPT_BLOCK((int) buffer, key);
//
//			fseek(filepointer, -(8 - fillUp), SEEK_CUR); //ajust the filepointer to write wher u started to read
//			fwrite(buffer, 1, (8 - fillUp), filepointer);
//
//		}
//	}
}
	void concatFromInttoInt(int arr1[2], int arr2[8]) {
		int clean = 0x000000ff;
		unsigned int a, b, c, d;
		//save vals
		a = arr1[0];
		b = arr1[0];
		c = arr1[0];
		d = arr1[0];
		//shift to right pos
		a = (a >> 24);
		b = (b >> 16);
		c = (c >> 8);
		//clean uf the upper 24 bits
		a = a & clean;
		b = b & clean;
		c = c & clean;
		d = d & clean;
		//store them in 8byte arr
		arr2[0] = a;
		arr2[1] = b;
		arr2[2] = c;
		arr2[3] = d;
		//second half f arr1
		a = arr1[1]; //save vals
		b = arr1[1];
		c = arr1[1];
		d = arr1[1];
		//shift to right pos
		a = (a >> 24);
		b = (b >> 16);
		c = (c >> 8);
		//clean uf the upper 24 bits
		a = a & clean;
		b = b & clean;
		c = c & clean;
		d = d & clean;
		//store them in 8byte arr
		arr2[4] = a;
		arr2[5] = b;
		arr2[6] = c;
		arr2[7] = d;

	}
	void concatFromIntToChar(int arr1[2], char arr2[8]) {
		int clean = 0x000000ff;
		unsigned int a, b, c, d;
		//save vals
		a = arr1[0];
		b = arr1[0];
		c = arr1[0];
		d = arr1[0];
		//shift to right pos
		a = (a >> 24);
		b = (b >> 16);
		c = (c >> 8);
		//clean uf the upper 24 bits
		a = a & clean;
		b = b & clean;
		c = c & clean;
		d = d & clean;
		//store them in 8byte arr
		arr2[0] = a;
		arr2[1] = b;
		arr2[2] = c;
		arr2[3] = d;
		//second half f arr1
		a = arr1[1]; //save vals
		b = arr1[1];
		c = arr1[1];
		d = arr1[1];
		//shift to right pos
		a = (a >> 24);
		b = (b >> 16);
		c = (c >> 8);
		//clean uf the upper 24 bits
		a = a & clean;
		b = b & clean;
		c = c & clean;
		d = d & clean;
		//store them in 8byte arr
		arr2[4] = a;
		arr2[5] = b;
		arr2[6] = c;
		arr2[7] = d;

	}

	void SPLITfromCharToInt(int arr1[2], char arr2[8]) { //https://stackoverflow.com/questions/16208555/concatenate-hex-numbers-in-c
		unsigned int a, b, c, d;
		a = arr2[0];
		b = arr2[1];
		c = arr2[2];
		d = arr2[3];
		unsigned int result = (a << 24) | (b << 16) | (c << 8) | d;
		arr1[0] = result;
		a = arr2[4];
		b = arr2[5];
		c = arr2[6];
		d = arr2[7];
		result = (a << 24) | (b << 16) | (c << 8) | d;
		arr1[1] = result;

	}
	void SPLITfromIntToint(int arr1[2], int arr2[8]) { //https://stackoverflow.com/questions/16208555/concatenate-hex-numbers-in-c
		unsigned int a, b, c, d;
		a = arr2[0];
		b = arr2[1];
		c = arr2[2];
		d = arr2[3];
		unsigned int result = (a << 24) | (b << 16) | (c << 8) | d;
		arr1[0] = result;
		a = arr2[4];
		b = arr2[5];
		c = arr2[6];
		d = arr2[7];
		result = (a << 24) | (b << 16) | (c << 8) | d;
		arr1[1] = result;

	}
	int main(int argc, char **argv) {
//	int v[2]={ 0x61626364, 	0x65666768};
//
//	XTEA_ENCRYPT_BLOCK(v,key);
//
//	printf("encrypted: %d", v[0]);
//	printf("\n");
//	printf("encrypted: %d", v[1]);
//	printf("\n");
//
//	XTEA_DECRYPT_BLOCK(v,key);
//
//	printf("decrypted: %d", v[0]);
//	printf("\n");
//	printf("decrypted: %d", v[1]);
//	printf("\n");
//	int x = 0x02;
		FILE *filepointer;
		filepointer =
				fopen(
						"C:\\Users\\achil\\Documents\\TUM\\Semester 2\\ERA-Praktikum\\Projekt\\Tests\\abc.txt",
						"r+");
		XTEA__TEST(true, filepointer);
		XTEA__TEST(false, filepointer);
		//XTEA(false, filepointer);

		return 0;
	}
//int main(int argc, char** argv) {
//	int v[2];
//	int b[2];
//	v[0]=1346797643;
//	v[1]=976431346;
//	b[0]=1346797643;
//	b[1]=976431346;
//	int key[4] = { 0xABCD, 0xDCBA, 0x1234, 0x4321 };
//	XTEA_ENCRYPT_BLOCK(v,key);
//	XTEA_ENCRYPT_BLOCK(b,key);
//	XTEA_DECRYPT_BLOCK(v,key);
//	XTEA_DECRYPT_BLOCK(b,key);
//	printf("decrypted: %d", v[0]);
//	printf("\n");
//	 printf("decrypted: %d", b[0]);
//	 	 printf("\n");
//	printf("decrypted: %d", b[1]);
//	 printf("\n");
//	 printf("decrypted: %d", v[1]);
//	 	 printf("\n");
//	return 0;
//}
