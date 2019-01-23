/*
Made by Adrian Loteanu - adrianloteanu@yaoo.com
All copy rights reserved.
*/

#include "stdafx.h"
#include <thread>
#include <iostream>
#include <stdlib.h>
#include <future>
#include "MemoryPool.h"

typedef struct my_data_type{
	int a;
	char b;
	double c;
	char d[10];
}TObject;

typedef struct my_large_data_type{
	int a;
	char d[2044];
}THugeObject;
#define TYPE double

//basic functionality test
bool test0(){

	bool passed = false;

	std::cout << "Running test0() - basic functionality of the MemoryPool with type char \n";

	MemoryPool<char> *mp = new MemoryPool<char>(8);
	size_t cap = mp->getPoolCapacity();

	std::cout << "Allocated pool of size 8. Get capacity returned " << cap<<" Expected: 8 \n";
	if (cap == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 element of type char \n";
	char* result = mp->alloc();
	std::cout << "Expected non-null address. mp->alloc() returned address " << (void*)result<<"\n";
	if (result != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	size_t allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 1 mp->getAllocatedElementNumber() returned "<<allocated<<"\n";
	if (allocated == 1){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Writing the character M to the char variable\n";
	*result = 'M';
	std::cout << "Reading the value of the char variable. Expected M. Read: "<<(char)*result<<"\n";
	if ((char)*result == 'M'){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout <<" Calling mp->free("<<(void*)result<<") \n";
	mp->free(result);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated<<"\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Testing resiliance to invalid free call: Calling mp->free(" << (void*)result << ") again \n";
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 5 elements \n";
	char *x[5];
	for (int i = 0; i < 5; i++){
		x[i] = mp->alloc();
	}
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 5 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 5){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Testing that the 5 allocated pointers are non-null\n";
	for (int i = 0; i < 5; i++){
		if (x[i] == nullptr){
			std::cout << "Expected 5 non-null pointers allocated. Got: \n";
			for (int j = 0; j <= i; j++){
				std::cout << (void*)x[j];
			}
			std::cout<<"\nTEST FAILED\n";
			return passed;
		}
	}
	std::cout << "TEST PASSED\n";

	std::cout << "Attempting to write values to allocated memory regions (Should not crash): \n";
	*x[0] = 'A';
	*x[1] = 'B';
	*x[2] = 'C';
	*x[3] = 'D';
	*x[4] = 'E';
	if (*x[0]=='A' && *x[1] == 'B' && *x[2] == 'C' && *x[3] == 'D' && *x[4] == 'E' ){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 3 additional elements: \n";
	char* y[4];
	y[0] = mp->alloc();
	y[1] = mp->alloc();
	y[2] = mp->alloc();

	std::cout << "Expected non-null pointers. Received " << (void*)y[0] << " " << (void*)y[1] << " " << (void*)y[2] << "\n";
	if (y[0] != nullptr && y[1] != nullptr && y[2] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 8 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	y[3] = mp->alloc();
	std::cout << "Expected nullptr, received " << (void*)y[3] << " \n";
	if (y[3] != nullptr){
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "TEST PASSED\n";
	std::cout << "Allocating 1 additional element: \n";
	y[3] = mp->alloc();
	std::cout << "Expected nullptr, received " << (void*)y[3] << " \n";
	if (y[3] != nullptr){
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "TEST PASSED\n";
	std::cout << "Allocating 1 additional element: \n";
	y[3] = mp->alloc();
	std::cout << "Expected nullptr, received " << (void*)y[3] << " \n";
	if (y[3] != nullptr){
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "TEST PASSED\n";
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 8 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Freeing 1 element. Calling mp->free("<<(void*)x[2]<<") \n";
	mp->free(x[2]);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 7 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 7){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	x[2] = nullptr;

	std::cout << "Allocating 1 additional element: \n";
	x[2] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[2] << " \n";
	if (x[2] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 8 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Freeing 2 elements. Calling mp->free(" << (void*)x[0] << ") and mp->free("<<(void*)x[4]<<") \n";
	mp->free(x[0]);
	mp->free(x[4]);

	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 6 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 6){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	x[0] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[0] << " \n";
	if (x[0] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	x[4] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[4] << " \n";
	if (x[4] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Freeing 3 elements. Calling mp->free(" << (void*)x[0] << ") "<<"mp->free("<<(void*)x[1]<<")"<<" and mp->free(" << (void*)x[2] << ") \n";
	mp->free(x[0]);
	mp->free(x[1]);
	mp->free(x[2]);

	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 5 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 5){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "Will attempt to free all elements in the queue including already freed ones. \n";
	mp->free(x[0]);
	mp->free(x[1]);
	mp->free(x[2]);
	mp->free(x[3]);
	mp->free(x[4]);
	mp->free(y[0]);
	mp->free(y[1]);
	mp->free(y[2]);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	x[0] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[0] << " \n";
	if (x[0] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}


	std::cout << "Calling free with a non managed memory address \n";
	mp->free((char*)0x11);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 1 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 1){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "Freeing 1 element \n";
	mp->free(x[0]);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "All functionality tests on type char PASSED\n";


	passed = true;
	return passed;

	delete mp;
}


bool test1(){

	bool passed = false;

	std::cout << "Running test1() - basic functionality of the MemoryPool with type short \n";

	MemoryPool<short> *mp = new MemoryPool<short>(8);
	size_t cap = mp->getPoolCapacity();

	std::cout << "Allocated pool of size 8. Get capacity returned " << cap << " Expected: 8 \n";
	if (cap == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 element of type char \n";
	short* result = mp->alloc();
	std::cout << "Expected non-null address. mp->alloc() returned address " << (void*)result << "\n";
	if (result != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	size_t allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 1 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 1){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Writing the value 17 to the char variable\n";
	*result = 17;
	std::cout << "Reading the value of the char variable. Expected 17. Read: " << (short)*result << "\n";
	if ((char)*result == 17){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << " Calling mp->free(" << (void*)result << ") \n";
	mp->free(result);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Testing resiliance to invalid free call: Calling mp->free(" << (void*)result << ") again \n";
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 5 elements \n";
	short *x[5];
	for (int i = 0; i < 5; i++){
		x[i] = mp->alloc();
	}
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 5 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 5){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Testing that the 5 allocated pointers are non-null\n";
	for (int i = 0; i < 5; i++){
		if (x[i] == nullptr){
			std::cout << "Expected 5 non-null pointers allocated. Got: \n";
			for (int j = 0; j <= i; j++){
				std::cout << (void*)x[j];
			}
			std::cout << "\nTEST FAILED\n";
			return passed;
		}
	}
	std::cout << "TEST PASSED\n";

	std::cout << "Attempting to write values to allocated memory regions (Should not crash): \n";
	*x[0] = 2;
	*x[1] = 3;
	*x[2] = 5;
	*x[3] = 7;
	*x[4] = 11;
	if (*x[0] == 2 && *x[1] == 3 && *x[2] == 5 && *x[3] == 7 && *x[4] == 11){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 3 additional elements: \n";
	short* y[4];
	y[0] = mp->alloc();
	y[1] = mp->alloc();
	y[2] = mp->alloc();

	std::cout << "Expected non-null pointers. Received " << (void*)y[0] << " " << (void*)y[1] << " " << (void*)y[2] << "\n";
	if (y[0] != nullptr && y[1] != nullptr && y[2] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 8 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	y[3] = mp->alloc();
	std::cout << "Expected nullptr, received " << (void*)y[3] << " \n";
	if (y[3] != nullptr){
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "TEST PASSED\n";
	std::cout << "Allocating 1 additional element: \n";
	y[3] = mp->alloc();
	std::cout << "Expected nullptr, received " << (void*)y[3] << " \n";
	if (y[3] != nullptr){
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "TEST PASSED\n";
	std::cout << "Allocating 1 additional element: \n";
	y[3] = mp->alloc();
	std::cout << "Expected nullptr, received " << (void*)y[3] << " \n";
	if (y[3] != nullptr){
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "TEST PASSED\n";
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 8 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Freeing 1 element. Calling mp->free(" << (void*)x[2] << ") \n";
	mp->free(x[2]);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 7 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 7){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	x[2] = nullptr;

	std::cout << "Allocating 1 additional element: \n";
	x[2] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[2] << " \n";
	if (x[2] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 8 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Freeing 2 elements. Calling mp->free(" << (void*)x[0] << ") and mp->free(" << (void*)x[4] << ") \n";
	mp->free(x[0]);
	mp->free(x[4]);

	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 6 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 6){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	x[0] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[0] << " \n";
	if (x[0] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	x[4] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[4] << " \n";
	if (x[4] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Freeing 3 elements. Calling mp->free(" << (void*)x[0] << ") " << "mp->free(" << (void*)x[1] << ")" << " and mp->free(" << (void*)x[2] << ") \n";
	mp->free(x[0]);
	mp->free(x[1]);
	mp->free(x[2]);

	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 5 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 5){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "Will attempt to free all elements in the queue including already freed ones. \n";
	mp->free(x[0]);
	mp->free(x[1]);
	mp->free(x[2]);
	mp->free(x[3]);
	mp->free(x[4]);
	mp->free(y[0]);
	mp->free(y[1]);
	mp->free(y[2]);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	x[0] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[0] << " \n";
	if (x[0] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}


	std::cout << "Calling free with a non managed memory address \n";
	mp->free((short*)0x11);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 1 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 1){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "Freeing 1 element \n";
	mp->free(x[0]);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "All functionality tests on type short PASSED\n";

	passed = true;
	return passed;

	delete mp;


}

bool test2(){
	bool passed = false;
	std::cout << "Running test1() - basic functionality of the MemoryPool with type int \n";

	MemoryPool<int> *mp = new MemoryPool<int>(8);
	size_t cap = mp->getPoolCapacity();

	std::cout << "Allocated pool of size 8. Get capacity returned " << cap << " Expected: 8 \n";
	if (cap == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 element of type char \n";
	int* result = mp->alloc();
	std::cout << "Expected non-null address. mp->alloc() returned address " << (void*)result << "\n";
	if (result != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	size_t allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 1 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 1){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Writing the value 17 to the char variable\n";
	*result = 17;
	std::cout << "Reading the value of the char variable. Expected 17. Read: " << (int)*result << "\n";
	if ((char)*result == 17){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << " Calling mp->free(" << (void*)result << ") \n";
	mp->free(result);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Testing resiliance to invalid free call: Calling mp->free(" << (void*)result << ") again \n";
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 5 elements \n";
	int *x[5];
	for (int i = 0; i < 5; i++){
		x[i] = mp->alloc();
	}
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 5 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 5){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Testing that the 5 allocated pointers are non-null\n";
	for (int i = 0; i < 5; i++){
		if (x[i] == nullptr){
			std::cout << "Expected 5 non-null pointers allocated. Got: \n";
			for (int j = 0; j <= i; j++){
				std::cout << (void*)x[j];
			}
			std::cout << "\nTEST FAILED\n";
			return passed;
		}
	}
	std::cout << "TEST PASSED\n";

	std::cout << "Attempting to write values to allocated memory regions (Should not crash): \n";
	*x[0] = 2;
	*x[1] = 3;
	*x[2] = 5;
	*x[3] = 7;
	*x[4] = 11;
	if (*x[0] == 2 && *x[1] == 3 && *x[2] == 5 && *x[3] == 7 && *x[4] == 11){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 3 additional elements: \n";
	int* y[4];
	y[0] = mp->alloc();
	y[1] = mp->alloc();
	y[2] = mp->alloc();

	std::cout << "Expected non-null pointers. Received " << (void*)y[0] << " " << (void*)y[1] << " " << (void*)y[2] << "\n";
	if (y[0] != nullptr && y[1] != nullptr && y[2] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 8 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	y[3] = mp->alloc();
	std::cout << "Expected nullptr, received " << (void*)y[3] << " \n";
	if (y[3] != nullptr){
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "TEST PASSED\n";
	std::cout << "Allocating 1 additional element: \n";
	y[3] = mp->alloc();
	std::cout << "Expected nullptr, received " << (void*)y[3] << " \n";
	if (y[3] != nullptr){
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "TEST PASSED\n";
	std::cout << "Allocating 1 additional element: \n";
	y[3] = mp->alloc();
	std::cout << "Expected nullptr, received " << (void*)y[3] << " \n";
	if (y[3] != nullptr){
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "TEST PASSED\n";
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 8 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Freeing 1 element. Calling mp->free(" << (void*)x[2] << ") \n";
	mp->free(x[2]);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 7 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 7){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	x[2] = nullptr;

	std::cout << "Allocating 1 additional element: \n";
	x[2] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[2] << " \n";
	if (x[2] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 8 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Freeing 2 elements. Calling mp->free(" << (void*)x[0] << ") and mp->free(" << (void*)x[4] << ") \n";
	mp->free(x[0]);
	mp->free(x[4]);

	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 6 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 6){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	x[0] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[0] << " \n";
	if (x[0] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	x[4] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[4] << " \n";
	if (x[4] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Freeing 3 elements. Calling mp->free(" << (void*)x[0] << ") " << "mp->free(" << (void*)x[1] << ")" << " and mp->free(" << (void*)x[2] << ") \n";
	mp->free(x[0]);
	mp->free(x[1]);
	mp->free(x[2]);

	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 5 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 5){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "Will attempt to free all elements in the queue including already freed ones. \n";
	mp->free(x[0]);
	mp->free(x[1]);
	mp->free(x[2]);
	mp->free(x[3]);
	mp->free(x[4]);
	mp->free(y[0]);
	mp->free(y[1]);
	mp->free(y[2]);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	x[0] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[0] << " \n";
	if (x[0] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}


	std::cout << "Calling free with a non managed memory address \n";
	mp->free((int*)0x11);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 1 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 1){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "Freeing 1 element \n";
	mp->free(x[0]);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "All functionality tests on type int PASSED\n";

	delete mp;
	passed = true;
	return passed;
	

}


bool test3(){
	bool passed = false;
	std::cout << "Running test1() - basic functionality of the MemoryPool with type long \n";

	MemoryPool<long> *mp = new MemoryPool<long>(8);
	size_t cap = mp->getPoolCapacity();

	std::cout << "Allocated pool of size 8. Get capacity returned " << cap << " Expected: 8 \n";
	if (cap == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 element of type char \n";
	long* result = mp->alloc();
	std::cout << "Expected non-null address. mp->alloc() returned address " << (void*)result << "\n";
	if (result != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	size_t allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 1 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 1){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Writing the value 17 to the char variable\n";
	*result = 17;
	std::cout << "Reading the value of the char variable. Expected 17. Read: " << (long)*result << "\n";
	if ((char)*result == 17){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << " Calling mp->free(" << (void*)result << ") \n";
	mp->free(result);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Testing resiliance to invalid free call: Calling mp->free(" << (void*)result << ") again \n";
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 5 elements \n";
	long *x[5];
	for (int i = 0; i < 5; i++){
		x[i] = mp->alloc();
	}
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 5 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 5){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Testing that the 5 allocated pointers are non-null\n";
	for (int i = 0; i < 5; i++){
		if (x[i] == nullptr){
			std::cout << "Expected 5 non-null pointers allocated. Got: \n";
			for (int j = 0; j <= i; j++){
				std::cout << (void*)x[j];
			}
			std::cout << "\nTEST FAILED\n";
			return passed;
		}
	}
	std::cout << "TEST PASSED\n";

	std::cout << "Attempting to write values to allocated memory regions (Should not crash): \n";
	*x[0] = 2;
	*x[1] = 3;
	*x[2] = 5;
	*x[3] = 7;
	*x[4] = 11;
	if (*x[0] == 2 && *x[1] == 3 && *x[2] == 5 && *x[3] == 7 && *x[4] == 11){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 3 additional elements: \n";
	long* y[4];
	y[0] = mp->alloc();
	y[1] = mp->alloc();
	y[2] = mp->alloc();

	std::cout << "Expected non-null pointers. Received " << (void*)y[0] << " " << (void*)y[1] << " " << (void*)y[2] << "\n";
	if (y[0] != nullptr && y[1] != nullptr && y[2] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 8 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	y[3] = mp->alloc();
	std::cout << "Expected nullptr, received " << (void*)y[3] << " \n";
	if (y[3] != nullptr){
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "TEST PASSED\n";
	std::cout << "Allocating 1 additional element: \n";
	y[3] = mp->alloc();
	std::cout << "Expected nullptr, received " << (void*)y[3] << " \n";
	if (y[3] != nullptr){
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "TEST PASSED\n";
	std::cout << "Allocating 1 additional element: \n";
	y[3] = mp->alloc();
	std::cout << "Expected nullptr, received " << (void*)y[3] << " \n";
	if (y[3] != nullptr){
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "TEST PASSED\n";
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 8 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Freeing 1 element. Calling mp->free(" << (void*)x[2] << ") \n";
	mp->free(x[2]);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 7 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 7){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	x[2] = nullptr;

	std::cout << "Allocating 1 additional element: \n";
	x[2] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[2] << " \n";
	if (x[2] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 8 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Freeing 2 elements. Calling mp->free(" << (void*)x[0] << ") and mp->free(" << (void*)x[4] << ") \n";
	mp->free(x[0]);
	mp->free(x[4]);

	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 6 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 6){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	x[0] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[0] << " \n";
	if (x[0] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	x[4] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[4] << " \n";
	if (x[4] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Freeing 3 elements. Calling mp->free(" << (void*)x[0] << ") " << "mp->free(" << (void*)x[1] << ")" << " and mp->free(" << (void*)x[2] << ") \n";
	mp->free(x[0]);
	mp->free(x[1]);
	mp->free(x[2]);

	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 5 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 5){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "Will attempt to free all elements in the queue including already freed ones. \n";
	mp->free(x[0]);
	mp->free(x[1]);
	mp->free(x[2]);
	mp->free(x[3]);
	mp->free(x[4]);
	mp->free(y[0]);
	mp->free(y[1]);
	mp->free(y[2]);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	x[0] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[0] << " \n";
	if (x[0] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}


	std::cout << "Calling free with a non managed memory address \n";
	mp->free((long*)0x11);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 1 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 1){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "Freeing 1 element \n";
	mp->free(x[0]);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "All functionality tests on type long PASSED\n";

	delete mp;
	passed = true;
	return passed;


}


bool test4(){
	bool passed = false;
	std::cout << "Running test1() - basic functionality of the MemoryPool with type double \n";

	MemoryPool<double> *mp = new MemoryPool<double>(8);
	size_t cap = mp->getPoolCapacity();

	std::cout << "Allocated pool of size 8. Get capacity returned " << cap << " Expected: 8 \n";
	if (cap == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 element of type char \n";
	double* result = mp->alloc();
	std::cout << "Expected non-null address. mp->alloc() returned address " << (void*)result << "\n";
	if (result != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	size_t allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 1 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 1){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Writing the value 17 to the char variable\n";
	*result = 17;
	std::cout << "Reading the value of the char variable. Expected 17. Read: " << (double)*result << "\n";
	if ((char)*result == 17){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << " Calling mp->free(" << (void*)result << ") \n";
	mp->free(result);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Testing resiliance to invalid free call: Calling mp->free(" << (void*)result << ") again \n";
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 5 elements \n";
	double *x[5];
	for (int i = 0; i < 5; i++){
		x[i] = mp->alloc();
	}
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 5 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 5){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Testing that the 5 allocated pointers are non-null\n";
	for (int i = 0; i < 5; i++){
		if (x[i] == nullptr){
			std::cout << "Expected 5 non-null pointers allocated. Got: \n";
			for (int j = 0; j <= i; j++){
				std::cout << (void*)x[j];
			}
			std::cout << "\nTEST FAILED\n";
			return passed;
		}
	}
	std::cout << "TEST PASSED\n";

	std::cout << "Attempting to write values to allocated memory regions (Should not crash): \n";
	*x[0] = 2;
	*x[1] = 3;
	*x[2] = 5;
	*x[3] = 7;
	*x[4] = 11;
	if (*x[0] == 2 && *x[1] == 3 && *x[2] == 5 && *x[3] == 7 && *x[4] == 11){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 3 additional elements: \n";
	double* y[4];
	y[0] = mp->alloc();
	y[1] = mp->alloc();
	y[2] = mp->alloc();

	std::cout << "Expected non-null pointers. Received " << (void*)y[0] << " " << (void*)y[1] << " " << (void*)y[2] << "\n";
	if (y[0] != nullptr && y[1] != nullptr && y[2] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 8 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	y[3] = mp->alloc();
	std::cout << "Expected nullptr, received " << (void*)y[3] << " \n";
	if (y[3] != nullptr){
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "TEST PASSED\n";
	std::cout << "Allocating 1 additional element: \n";
	y[3] = mp->alloc();
	std::cout << "Expected nullptr, received " << (void*)y[3] << " \n";
	if (y[3] != nullptr){
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "TEST PASSED\n";
	std::cout << "Allocating 1 additional element: \n";
	y[3] = mp->alloc();
	std::cout << "Expected nullptr, received " << (void*)y[3] << " \n";
	if (y[3] != nullptr){
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "TEST PASSED\n";
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 8 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Freeing 1 element. Calling mp->free(" << (void*)x[2] << ") \n";
	mp->free(x[2]);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 7 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 7){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	x[2] = nullptr;

	std::cout << "Allocating 1 additional element: \n";
	x[2] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[2] << " \n";
	if (x[2] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 8 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Freeing 2 elements. Calling mp->free(" << (void*)x[0] << ") and mp->free(" << (void*)x[4] << ") \n";
	mp->free(x[0]);
	mp->free(x[4]);

	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 6 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 6){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	x[0] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[0] << " \n";
	if (x[0] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	x[4] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[4] << " \n";
	if (x[4] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Freeing 3 elements. Calling mp->free(" << (void*)x[0] << ") " << "mp->free(" << (void*)x[1] << ")" << " and mp->free(" << (void*)x[2] << ") \n";
	mp->free(x[0]);
	mp->free(x[1]);
	mp->free(x[2]);

	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 5 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 5){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "Will attempt to free all elements in the queue including already freed ones. \n";
	mp->free(x[0]);
	mp->free(x[1]);
	mp->free(x[2]);
	mp->free(x[3]);
	mp->free(x[4]);
	mp->free(y[0]);
	mp->free(y[1]);
	mp->free(y[2]);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	x[0] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[0] << " \n";
	if (x[0] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}


	std::cout << "Calling free with a non managed memory address \n";
	mp->free((double*)0x11);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 1 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 1){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "Freeing 1 element \n";
	mp->free(x[0]);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "All functionality tests on type double PASSED\n";


	delete mp;

	passed = true;
	return passed;


}

bool test5(){
	bool passed = false;
	std::cout << "Running test1() - basic functionality of the MemoryPool with 20 byte object \n";

	MemoryPool<TObject> *mp = new MemoryPool<TObject>(8);
	size_t cap = mp->getPoolCapacity();

	std::cout << "Allocated pool of size 8. Get capacity returned " << cap << " Expected: 8 \n";
	if (cap == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 element of type char \n";
	TObject* result = mp->alloc();
	std::cout << "Expected non-null address. mp->alloc() returned address " << (void*)result << "\n";
	if (result != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	size_t allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 1 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 1){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Writing the value 17 to the variable member \n";
	result->a = 17;
	std::cout << "Reading the value of the variable. Expected 17. Read: " << result->a << "\n";
	if (result->a == 17){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << " Calling mp->free(" << (void*)result << ") \n";
	mp->free(result);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Testing resiliance to invalid free call: Calling mp->free(" << (void*)result << ") again \n";
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 5 elements \n";
	TObject *x[5];
	for (int i = 0; i < 5; i++){
		x[i] = mp->alloc();
	}
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 5 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 5){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Testing that the 5 allocated pointers are non-null\n";
	for (int i = 0; i < 5; i++){
		if (x[i] == nullptr){
			std::cout << "Expected 5 non-null pointers allocated. Got: \n";
			for (int j = 0; j <= i; j++){
				std::cout << (void*)x[j];
			}
			std::cout << "\nTEST FAILED\n";
			return passed;
		}
	}
	std::cout << "TEST PASSED\n";

	std::cout << "Attempting to write values to allocated memory regions (Should not crash): \n";
	x[0]->a = 2;
	x[1]->a = 3;
	x[2]->a = 5;
	x[3]->a = 7;
	x[4]->a = 11;
	if (x[0]->a == 2 && x[1]->a == 3 && x[2]->a == 5 && x[3]->a == 7 && x[4]->a == 11){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 3 additional elements: \n";
	TObject* y[4];
	y[0] = mp->alloc();
	y[1] = mp->alloc();
	y[2] = mp->alloc();

	std::cout << "Expected non-null pointers. Received " << (void*)y[0] << " " << (void*)y[1] << " " << (void*)y[2] << "\n";
	if (y[0] != nullptr && y[1] != nullptr && y[2] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 8 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	y[3] = mp->alloc();
	std::cout << "Expected nullptr, received " << (void*)y[3] << " \n";
	if (y[3] != nullptr){
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "TEST PASSED\n";
	std::cout << "Allocating 1 additional element: \n";
	y[3] = mp->alloc();
	std::cout << "Expected nullptr, received " << (void*)y[3] << " \n";
	if (y[3] != nullptr){
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "TEST PASSED\n";
	std::cout << "Allocating 1 additional element: \n";
	y[3] = mp->alloc();
	std::cout << "Expected nullptr, received " << (void*)y[3] << " \n";
	if (y[3] != nullptr){
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "TEST PASSED\n";
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 8 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Freeing 1 element. Calling mp->free(" << (void*)x[2] << ") \n";
	mp->free(x[2]);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 7 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 7){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	x[2] = nullptr;

	std::cout << "Allocating 1 additional element: \n";
	x[2] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[2] << " \n";
	if (x[2] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 8 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Freeing 2 elements. Calling mp->free(" << (void*)x[0] << ") and mp->free(" << (void*)x[4] << ") \n";
	mp->free(x[0]);
	mp->free(x[4]);

	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 6 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 6){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	x[0] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[0] << " \n";
	if (x[0] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	x[4] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[4] << " \n";
	if (x[4] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Freeing 3 elements. Calling mp->free(" << (void*)x[0] << ") " << "mp->free(" << (void*)x[1] << ")" << " and mp->free(" << (void*)x[2] << ") \n";
	mp->free(x[0]);
	mp->free(x[1]);
	mp->free(x[2]);

	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 5 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 5){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "Will attempt to free all elements in the queue including already freed ones. \n";
	mp->free(x[0]);
	mp->free(x[1]);
	mp->free(x[2]);
	mp->free(x[3]);
	mp->free(x[4]);
	mp->free(y[0]);
	mp->free(y[1]);
	mp->free(y[2]);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	x[0] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[0] << " \n";
	if (x[0] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}


	std::cout << "Calling free with a non managed memory address \n";
	mp->free((TObject*)0x11);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 1 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 1){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "Freeing 1 element \n";
	mp->free(x[0]);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "All functionality tests on type TObject PASSED\n";

	delete mp;

	passed = true;
	return passed;


}


bool test6(){
	bool passed = false;
	std::cout << "Running test1() - basic functionality of the MemoryPool with 2048 byte object \n";

	MemoryPool<THugeObject> *mp = new MemoryPool<THugeObject>(8);
	size_t cap = mp->getPoolCapacity();

	std::cout << "Allocated pool of size 8. Get capacity returned " << cap << " Expected: 8 \n";
	if (cap == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 element of type char \n";
	THugeObject* result = mp->alloc();
	std::cout << "Expected non-null address. mp->alloc() returned address " << (void*)result << "\n";
	if (result != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	size_t allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 1 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 1){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Writing the value 17 to the variable member \n";
	result->a = 17;
	std::cout << "Reading the value of the variable. Expected 17. Read: " << result->a << "\n";
	if (result->a == 17){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << " Calling mp->free(" << (void*)result << ") \n";
	mp->free(result);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Testing resiliance to invalid free call: Calling mp->free(" << (void*)result << ") again \n";
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 5 elements \n";
	THugeObject *x[5];
	for (int i = 0; i < 5; i++){
		x[i] = mp->alloc();
	}
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 5 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 5){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Testing that the 5 allocated pointers are non-null\n";
	for (int i = 0; i < 5; i++){
		if (x[i] == nullptr){
			std::cout << "Expected 5 non-null pointers allocated. Got: \n";
			for (int j = 0; j <= i; j++){
				std::cout << (void*)x[j];
			}
			std::cout << "\nTEST FAILED\n";
			return passed;
		}
	}
	std::cout << "TEST PASSED\n";

	std::cout << "Attempting to write values to allocated memory regions (Should not crash): \n";
	x[0]->a = 2;
	x[1]->a = 3;
	x[2]->a = 5;
	x[3]->a = 7;
	x[4]->a = 11;
	if (x[0]->a == 2 && x[1]->a == 3 && x[2]->a == 5 && x[3]->a == 7 && x[4]->a == 11){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 3 additional elements: \n";
	THugeObject* y[4];
	y[0] = mp->alloc();
	y[1] = mp->alloc();
	y[2] = mp->alloc();

	std::cout << "Expected non-null pointers. Received " << (void*)y[0] << " " << (void*)y[1] << " " << (void*)y[2] << "\n";
	if (y[0] != nullptr && y[1] != nullptr && y[2] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 8 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	y[3] = mp->alloc();
	std::cout << "Expected nullptr, received " << (void*)y[3] << " \n";
	if (y[3] != nullptr){
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "TEST PASSED\n";
	std::cout << "Allocating 1 additional element: \n";
	y[3] = mp->alloc();
	std::cout << "Expected nullptr, received " << (void*)y[3] << " \n";
	if (y[3] != nullptr){
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "TEST PASSED\n";
	std::cout << "Allocating 1 additional element: \n";
	y[3] = mp->alloc();
	std::cout << "Expected nullptr, received " << (void*)y[3] << " \n";
	if (y[3] != nullptr){
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "TEST PASSED\n";
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 8 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Freeing 1 element. Calling mp->free(" << (void*)x[2] << ") \n";
	mp->free(x[2]);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 7 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 7){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	x[2] = nullptr;

	std::cout << "Allocating 1 additional element: \n";
	x[2] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[2] << " \n";
	if (x[2] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 8 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 8){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Freeing 2 elements. Calling mp->free(" << (void*)x[0] << ") and mp->free(" << (void*)x[4] << ") \n";
	mp->free(x[0]);
	mp->free(x[4]);

	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 6 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 6){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	x[0] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[0] << " \n";
	if (x[0] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	x[4] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[4] << " \n";
	if (x[4] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Freeing 3 elements. Calling mp->free(" << (void*)x[0] << ") " << "mp->free(" << (void*)x[1] << ")" << " and mp->free(" << (void*)x[2] << ") \n";
	mp->free(x[0]);
	mp->free(x[1]);
	mp->free(x[2]);

	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 5 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 5){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "Will attempt to free all elements in the queue including already freed ones. \n";
	mp->free(x[0]);
	mp->free(x[1]);
	mp->free(x[2]);
	mp->free(x[3]);
	mp->free(x[4]);
	mp->free(y[0]);
	mp->free(y[1]);
	mp->free(y[2]);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	std::cout << "Allocating 1 additional element: \n";
	x[0] = mp->alloc();
	std::cout << "Expected non-null pointer, received " << (void*)x[0] << " \n";
	if (x[0] != nullptr){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}


	std::cout << "Calling free with a non managed memory address \n";
	mp->free((THugeObject*)0x11);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 1 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 1){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "Freeing 1 element \n";
	mp->free(x[0]);
	allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	std::cout << "All functionality tests on type THugeObject (2048 bytes) PASSED\n";

	delete mp;

	passed = true;

	return passed;


}

bool test7(){
	bool passed = false;

	std::cout << "Attempting to allocate a very large pool. Expect allocation to fail unless on a system with huge amount of memory \n";
	std::cout << "Expected output: application does not crash \n";
	MemoryPool<THugeObject> *mp = new MemoryPool<THugeObject>(10000000000);
	std::cout << "allocated memory pool get capacity returned "<<mp->getPoolCapacity();

	delete mp;
	passed = true;
	return passed;
}

void test_fcn_t8(MemoryPool<double> *mp, int retval[2], int id, double *v[5000]){

	int i;
	
	int null_count = 0;

	for (i = 0; i < 5000; i++){
		v[i] = mp->alloc();
		if (v[i] != nullptr){
			*v[i] = 3.141592 * i;
		}
		else{
			null_count++;
		}
	}

	retval[id] = null_count;

}

// thread safety test
bool test8(){
	bool passed = false;
	std::cout << "Running thread safety test. 2 Threads will attempt to allocate 5000 elements each from a 8000 element pool and write to the locations \n";
	MemoryPool<double> *mp = new MemoryPool<double>(8000);
	std::thread* x[2];
	int ret_val[2] = { 0 };
	double *t1_data[5000];
	double *t2_data[5000];

	x[0] = new std::thread(test_fcn_t8, mp, ret_val, 0, t1_data);
	x[1] = new std::thread(test_fcn_t8, mp, ret_val, 1, t2_data);

	x[0]->join();
	x[1]->join();

	int sum = ret_val[0] + ret_val[1];
	std::cout << "Checking that threads could not allocate more space than 800 elements\n";
	if (sum != 200){
		std::cout << "TEST PASSED\n";
	}
	else
	{
		std::cout << "TEST FAILED\n";
		return passed;
	}
	size_t allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 8000 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 8000){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	for (int i = 0; i < 5000; i++){
		mp->free(t1_data[i]);
		mp->free(t2_data[i]);
	}
	delete mp;
	//delete mp;
	passed = true;
	return passed;
}




// functionality test
bool test9(){
	bool passed = true;
	MemoryPool<TYPE> *mp = new MemoryPool<TYPE>(8);
	TYPE *x[16];
	std::cout << "Running a series of operations on a memorypool and printing debug information \n";
	mp->printDebugPool();
	mp->printDebugList();

	x[0] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();

	x[1] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();

	x[2] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();

	x[3] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();

	mp->free((TYPE*)x[1]);

	mp->printDebugPool();
	mp->printDebugList();

	x[4] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();


	x[5] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();

	x[1] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();

	x[6] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();


	x[7] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();

	x[8] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();

	x[9] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();

	mp->free((TYPE*)x[2]);

	mp->printDebugPool();
	mp->printDebugList();

	x[9] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();

	mp->free((TYPE*)x[0]);

	mp->printDebugPool();
	mp->printDebugList();

	mp->free((TYPE*)x[4]);

	mp->printDebugPool();
	mp->printDebugList();

	mp->free((TYPE*)x[5]);

	mp->printDebugPool();
	mp->printDebugList();

	mp->free((TYPE*)x[9]);

	mp->printDebugPool();
	mp->printDebugList();

	for (int i = 0; i < 9; i++){
		mp->free((TYPE*)x[i]);

		mp->printDebugPool();
		mp->printDebugList();
	}
	x[0] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();

	x[1] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();

	x[2] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();

	x[3] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();

	mp->free((TYPE*)x[1]);

	mp->printDebugPool();
	mp->printDebugList();

	x[4] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();


	x[5] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();

	x[1] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();

	x[6] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();


	x[7] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();

	x[8] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();

	x[9] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();

	mp->free((TYPE*)x[2]);

	mp->printDebugPool();
	mp->printDebugList();

	x[9] = (TYPE*)mp->alloc();

	mp->printDebugPool();
	mp->printDebugList();

	mp->free((TYPE*)x[0]);

	mp->printDebugPool();
	mp->printDebugList();

	mp->free((TYPE*)x[4]);

	mp->printDebugPool();
	mp->printDebugList();

	mp->free((TYPE*)x[5]);

	mp->printDebugPool();
	mp->printDebugList();

	mp->free((TYPE*)x[9]);

	mp->printDebugPool();
	mp->printDebugList();

	for (int i = 0; i < 9; i++){
		mp->free((TYPE*)x[i]);

		mp->printDebugPool();
		mp->printDebugList();
	}

	size_t allocated = mp->getAllocatedElementNumber();
	std::cout << "Checking number of allocated elements. Expected = 0 mp->getAllocatedElementNumber() returned " << allocated << "\n";
	if (allocated == 0){
		std::cout << "TEST PASSED\n";
	}
	else{
		std::cout << "TEST FAILED\n";
		return passed;
	}

	delete mp;
	return passed;
}

// mixed alloc + free multi thead stress test 
void test_fcn_t10(MemoryPool<double> *mp){
	
	int i, j;
	double* dv[100];

	j = 0;
	for (i = 0; i < 10000; i++){
		double *d = mp->alloc();
		if (d == nullptr || j>99)
		{
			for (int k = 0; k<j; k++){
				mp->free(dv[k]);
			}
			j = 0;
			break;
		}
		*d = rand();
		dv[j++] = d;
	}

}


void test10(){
	MemoryPool<double> *mp = new MemoryPool<double>(800);
	std::thread* x[16];
	std::cout << " 16 thread mixed alloc + free stress test with double variables - Should not crash \n";
	for (int i = 0; i < 16; i++){
		x[i] = new std::thread(test_fcn_t10, mp);

	}

	for (int i = 0; i < 16; i++){
		x[i]->join();

	}
	delete mp;
	std::cout << "TEST PASSED\n";
}

void test_fcn_control_double(){

	int i;
	double* x[10000];
	double sum=0;
	for (i = 0; i < 10000; i++){
		double *d = new double;
		*d = 3.14*i;
		x[i] = d;
		sum += *d;
	}
	for (i = 0; i < 10000; i++){
		delete x[i];
	}

	
}

//alloc performance test small object
void performance_control_test_double(){
	
	std::thread* x[16];
	std::cout << " Using the standard new operator 16 thread alloc + free stress test with double variables and sequential alloc followed by free per thread\n";
	clock_t start = clock(), end;

	for (int i = 0; i < 16; i++){
		x[i] = new std::thread(test_fcn_control_double);

	}

	for (int i = 0; i < 16; i++){
		x[i]->join();

	}
	end = clock();

	double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
	std::cout << "\nTime = " << elapsed << " seconds Performance = " << 20000 / elapsed << " allocs + frees per sec for double type with standard new operator\n\n";


}


void test_fcn_t11(MemoryPool<double> *mp){

	int i;
	double* x[10000];

	for (i = 0; i < 10000; i++){
		double *d = mp->alloc();
		*d = 0;
		x[i] = d;
	}
	for (i = 0; i < 10000; i++){
		mp->free(x[i]);
	}
}

//alloc performance test small object
void test11(){
	MemoryPool<double> *mp = new MemoryPool<double>(160000);
	std::thread* x[16];
	std::cout << " 16 thread alloc + free stress test with double variables and sequential alloc followed by free per thread\n";
	clock_t start = clock(), end;

	for (int i = 0; i < 16; i++){
		x[i] = new std::thread(test_fcn_t11, mp);

	}

	for (int i = 0; i < 16; i++){
		x[i]->join();

	}
	end = clock();

	double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
	std::cout << "\nTime = " << elapsed << " seconds Performance = " << 20000 / elapsed << " allocs + frees per sec for double type\n\n";

	delete mp;
}

void test_fcn_t12(MemoryPool<TObject> *mp){

	int i;
	TObject* x[10000];

	for (i = 0; i < 10000; i++){
		TObject *d = mp->alloc();

		x[i] = d;
	}
	for (i = 0; i < 10000; i++){
		mp->free(x[i]);
	}
}

//alloc+free performance test large object
void test12(){
	MemoryPool<TObject> *mp = new MemoryPool<TObject>(160000);
	std::thread* x[16];
	std::cout << " 16 thread alloc + free stress test with 20 object variables and sequential alloc followed by free per thread\n\n";
	clock_t start = clock(), end;

	for (int i = 0; i < 16; i++){
		x[i] = new std::thread(test_fcn_t12, mp);

	}

	for (int i = 0; i < 16; i++){
		x[i]->join();

	}
	end = clock();

	double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
	std::cout << "\nTime = " << elapsed << " seconds Performance = " << 20000 / elapsed << " allocs + frees per sec for 20 byte object type\n\n";

	delete mp;
}

void test_fcn_t13(MemoryPool<char> *mp){

	int i;
	char* x[10000];

	for (i = 0; i < 10000; i++){
		char *d = mp->alloc();

		x[i] = d;
	}
	for (i = 0; i < 10000; i++){
		mp->free(x[i]);
	}
}

//alloc+free performance test char
void test13(){
	MemoryPool<char> *mp = new MemoryPool<char>(160000);
	std::thread* x[16];
	std::cout << " 16 thread alloc + free stress test with char variables and sequential alloc followed by free per thread\n\n";
	clock_t start = clock(), end;

	for (int i = 0; i < 16; i++){
		x[i] = new std::thread(test_fcn_t13, mp);

	}

	for (int i = 0; i < 16; i++){
		x[i]->join();

	}
	end = clock();

	double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
	std::cout << "\nTime = " << elapsed << " seconds Performance = " << 20000 / elapsed << " allocs + frees per sec for char type\n\n";

	delete mp;
}

void test_fcn_t14(MemoryPool<THugeObject> *mp){

	int i;
	THugeObject* x[1000];

	for (i = 0; i < 1000; i++){
		THugeObject *d = mp->alloc();

		x[i] = d;
	}
	for (i = 0; i < 1000; i++){
		mp->free(x[i]);
	}
}

//alloc+free performance test char
void test14(){
	MemoryPool<THugeObject> *mp = new MemoryPool<THugeObject>(16000);
	std::thread* x[16];
	std::cout << " 16 thread alloc + free stress test with 2048 byte object variables and sequential alloc followed by free per thread\n\n";
	clock_t start = clock(), end;

	for (int i = 0; i < 16; i++){
		x[i] = new std::thread(test_fcn_t14, mp);

	}

	for (int i = 0; i < 16; i++){
		x[i]->join();

	}
	end = clock();

	double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
	std::cout << "\nTime = " << elapsed << " seconds Performance = " << 2000 / elapsed << " allocs + frees per sec for 2048B type\n\n";

	delete mp;
}

void control_test_huge(){

	int i;
	THugeObject* x[1000];

	for (i = 0; i < 1000; i++){
		THugeObject *d = new THugeObject;

		x[i] = d;
		x[i]->a = 19;
	}
	for (i = 0; i < 1000; i++){
		delete x[i];
	}
}

//alloc+free performance test char
void performance_control_test_huge_object(){
	
	std::thread* x[16];
	std::cout << " 16 thread alloc + free stress test with 2048 byte object variables and sequential alloc followed by free per thread\n\n";
	clock_t start = clock(), end;

	for (int i = 0; i < 16; i++){
		x[i] = new std::thread(control_test_huge);

	}

	for (int i = 0; i < 16; i++){
		x[i]->join();

	}
	end = clock();

	double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
	std::cout << "\nTime = " << elapsed << " seconds Performance = " << 2000 / elapsed << " allocs + frees per sec for 2048B type using standard new operator\n\n";


}