/*
Made by Adrian Loteanu - adrianloteanu@yaoo.com
All copy rights reserved.
*/
#ifndef MEMORYPOOL_H
#define MEMORYPOOL_H

#include "stdafx.h"
#include <iostream>
#include <vector>
#include <thread>
#include <queue>
#include <mutex>
#include <functional>
#include <mutex>
#include <condition_variable>


template <class ELEM_TYPE> class MemoryPool {

public:
	MemoryPool(unsigned int num_threads);
	~MemoryPool();
	ELEM_TYPE* MemoryPool::alloc();
	void MemoryPool::free(ELEM_TYPE*);
	size_t getAllocatedElementNumber(); 
	size_t getPoolCapacity();
	void printDebugPool(); // only for debug, will lock structure while printing
	void printDebugList(); // only for debug, will lock structure while printing
private:
	union typeContainer{
		ELEM_TYPE element;
		ELEM_TYPE* element_address;
	};
	typeContainer* pool;
	char* raw_memory;
	typeContainer* free_list_start;
	typeContainer* free_list_end;
	typeContainer* start_of_memory_region;
	typeContainer* end_of_memory_region;
	size_t pool_size;
	size_t max(size_t a, size_t b);
	void storeAddressInElement(typeContainer &reference_to_target_element, ELEM_TYPE* address);
	ELEM_TYPE* extractAddressFromElement(typeContainer &element);
	unsigned char* bitfield; // O(N) extra memory needed for corruption verification
	unsigned int bits_per_bitfield_element = 8 * sizeof(unsigned char);
	std::mutex global_structure_mutex;
	size_t poolElementsAllocated;
}; // End class MemoryPool

// basic max between 2 unsigned integers
template <typename ELEM_TYPE>
size_t MemoryPool<ELEM_TYPE>::max(size_t a, size_t b){
	if (a > b) return a;
	return b;
}

// return the number of occupied elements in the pool
template <typename ELEM_TYPE>
size_t MemoryPool<ELEM_TYPE>::getAllocatedElementNumber(){
	return poolElementsAllocated;
}

//return pool size
template <typename ELEM_TYPE>
size_t MemoryPool<ELEM_TYPE>::getPoolCapacity(){
	return pool_size;
}


template <typename ELEM_TYPE>
void MemoryPool<ELEM_TYPE>::storeAddressInElement(typeContainer &reference_to_target_element, ELEM_TYPE* address){
	reference_to_target_element.element_address = address;
}

template <typename ELEM_TYPE>
ELEM_TYPE* MemoryPool<ELEM_TYPE>::extractAddressFromElement(typeContainer &element){
	ELEM_TYPE* element_ptr = element.element_address;
	return element_ptr;
}

template <typename ELEM_TYPE>
MemoryPool<ELEM_TYPE>::MemoryPool(size_t pool_size_num_elements){
	
	size_t i;
	poolElementsAllocated = 0;

	// allocate a fixed amount of space 
	// if allocation fails an exception should be thrown

	// in case objects are smaller than pointers we need a guarantee we can store pointers on top
	size_t element_size = max(sizeof(ELEM_TYPE), sizeof(ELEM_TYPE*));
	size_t bitfield_required_size = pool_size_num_elements / (8*sizeof(unsigned char))+1;
	try{
		this->bitfield = new unsigned char[bitfield_required_size];
		this->raw_memory = new char[element_size * pool_size_num_elements];
	}
	catch (const std::bad_alloc& e){
		std::cerr << "Error allocating memory in MemoryPool constructor. Required: " << element_size*pool_size_num_elements + bitfield_required_size << " bytes\n ";
		this->pool_size = 0;
		if (bitfield != nullptr){
			delete[] bitfield;
			bitfield = nullptr;
		}
		if (pool != nullptr){
			delete[] pool;
			pool = nullptr;
			raw_memory = nullptr;
		}
		return;
	}

	this->pool = (typeContainer*)raw_memory;
	if (pool == nullptr || bitfield == nullptr){
		
		std::cerr << "Error allocating memory in MemoryPool constructor. Required: " << element_size*pool_size_num_elements + bitfield_required_size << " bytes\n ";
		this->pool_size = 0;
		if (bitfield != nullptr)
			delete[] bitfield;
		if (pool != nullptr)
			delete[] pool;

		return;
	}
	this->pool_size = pool_size_num_elements;

	free_list_start = pool;
	free_list_end = &pool[pool_size-1];
	start_of_memory_region = pool;
	end_of_memory_region = &pool[pool_size - 1];

	for (i = 0; i < bitfield_required_size; i++){
		bitfield[i] = 0;
	}

	// use a linked list of free elements stored on top of the memory pool
	// each element will initially point to the next consecutive one in the memory pool 
	for (i = 0; i < pool_size - 1; i++){
		storeAddressInElement(pool[i], (ELEM_TYPE*)&pool[i + 1]);
	}
	storeAddressInElement(pool[pool_size - 1], nullptr);

	}

template <typename ELEM_TYPE>
MemoryPool<ELEM_TYPE>::~MemoryPool(){
	// deallocate reserved pool 
	if (raw_memory != nullptr)
		delete[] raw_memory;
	if (bitfield != nullptr)
		delete[] bitfield;
}

template <typename ELEM_TYPE>
void MemoryPool<ELEM_TYPE>::printDebugPool(){
	this->global_structure_mutex.lock();
	std::cout << "FreeList start = " << (void*)free_list_start << " FreeList end = " << (void*)free_list_end << " \n";
	for (unsigned int i = 0; i < pool_size; i++){
		ELEM_TYPE x = pool[i].element;
		ELEM_TYPE* x_ptr = pool[i].element_address;

		std::cout <<" i = "<< i << " &pool[i] = "<< (void*)&pool[i] <<" -> "<<(void*)x_ptr<<"\n" ;
	}
	this->global_structure_mutex.unlock();
}

template <typename ELEM_TYPE>
void MemoryPool<ELEM_TYPE>::printDebugList(){
	this->global_structure_mutex.lock();
	std::cout << "Free addresses: \n";
	for (typeContainer* i = free_list_start; i != nullptr; ){
		std::cout <<(void*)i<<" ";
		i = (typeContainer*)i->element_address;
	}
	std::cout << "\n";
	this->global_structure_mutex.unlock();
}

// O(1) - simply return the head of the free list
template <typename ELEM_TYPE>
ELEM_TYPE* MemoryPool<ELEM_TYPE>::alloc(){
	

	this->global_structure_mutex.lock();
	// this means no more space is left
	if (free_list_start == nullptr){
		this->global_structure_mutex.unlock();
		return nullptr;
	}

	ELEM_TYPE* result = (ELEM_TYPE*)free_list_start;
	
	//free_list_start-> next is inside first bytes of the value stored at that address
	free_list_start = (typeContainer*)free_list_start->element_address;
	 
	// just served last element, clear the list end as well
	if (free_list_start == nullptr){
		free_list_end = nullptr;
	}

	// set bitfield accounting of current allocation
	unsigned long offset = (unsigned long)result;
	offset -= (unsigned long)start_of_memory_region;
	offset /= sizeof(typeContainer);
	unsigned long location_in_bitfield = offset / bits_per_bitfield_element;
	unsigned long location_in_field_element = offset % bits_per_bitfield_element;
	bitfield[location_in_bitfield] |= ((unsigned char)0x1)<<location_in_field_element;

	poolElementsAllocated++;
	this->global_structure_mutex.unlock();
	return result;
}

// O(1) - add new free element to end of list
template <typename ELEM_TYPE>
void MemoryPool<ELEM_TYPE>::free(ELEM_TYPE* address){


	this->global_structure_mutex.lock();

	//free(nullptr) should do nothing
	if (address == nullptr){
		this->global_structure_mutex.unlock();
		return;
	}

	if ((void*)address < (void*)start_of_memory_region || (void*)address > (void*)end_of_memory_region){
		// someone is trying to free an address outside our scope. Do nothing (maybe throw/log error if desired)
		this->global_structure_mutex.unlock();
		return;
	}
	unsigned long offset = (long)address - (long)start_of_memory_region;
	
	if ( offset % sizeof(typeContainer) != 0){
		// someone is trying to free an address that is between objects. Do nothing (maybe throw/log error if desired)
		this->global_structure_mutex.unlock();
		return;
	}

	offset /= sizeof(typeContainer);
	unsigned long location_in_bitfield = offset / bits_per_bitfield_element;
	unsigned long location_in_field_element = offset % bits_per_bitfield_element;
	unsigned char isAllocatedMemoryRegion = bitfield[location_in_bitfield] & ((unsigned char)0x1 << location_in_field_element);
	unsigned char mask = ((unsigned char)0x1 << location_in_field_element);

	if (isAllocatedMemoryRegion == 0){
		//Someone is trying to free an already free region. This can cause data corruption if it goes through
		//The linked list would be broken. So ignore and if desired throw an error
		//The need to keep track of this adds O(N) extra space for the bitfield. If callers can be trusted this can be left out
		this->global_structure_mutex.unlock();
		return;
	}

	//is the list empty or not?
	if (free_list_end == nullptr){
		//list is empty - start a new one with the freed element
		free_list_end = (typeContainer*)address;
		storeAddressInElement(*free_list_end, nullptr);
		free_list_start = (typeContainer*)address;
	}
	else
	{
		typeContainer* asTypeContainer = (typeContainer*)address;
		//list is not empty - add freed element to last position
		storeAddressInElement(*free_list_end, address);
		storeAddressInElement(*asTypeContainer, nullptr);
		free_list_end = (typeContainer*)address;
	}
	
	poolElementsAllocated--;
	// set the free flag in the bitfield (set bit to 0)
	bitfield[location_in_bitfield] &= ~(((unsigned char)0x1) << location_in_field_element);

	this->global_structure_mutex.unlock();
	return;
}


#endif /*MEMORYPOOL_H*/