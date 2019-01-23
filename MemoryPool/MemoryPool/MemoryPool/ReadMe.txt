/*
Made by Adrian Loteanu - adrianloteanu@yaoo.com
All copy rights reserved.
*/

This application contains an implementation of a MemoryPool as per the requirement below:

Thread Safe Thread Pool  

Implement a thread pool that returns/frees only one type of object, and make it thread safe.  

template <class ELEM_TYPE> class MemoryPool { ELEM_TYPE* alloc(); void free(ELEM_TYPE*) }  

Your goal is to make it production ready with testing, benchmarking etc. Using Google Test or Google Benchmark is a plus.  

Submission: Please send us a link to your GitHub repo with the code. If you include tests, please include a brief README on how to run them. 
Any other documentation that you would like to submit is welcome.  Duration: We recommend spending 2-3 hours on this problem. 

The main function contains a series of tests. Run the applicaiton in a console to run those tests. (MemoryPool.exe)

Details follow:

The implementation is in MemoryPool.h

To use it in your project simply 

#include "MemoryPool.h"

and make sure the file is in the project path.

Usage instructions:

First initialize a memory pool variable with a desired data type:
	MemoryPool<TYPE> *mp = new MemoryPool<TYPE>(NUM_ELEMENTS_DESIRED);

The memory pool is of fixed size and will be able to allocate up to NUM_ELEMENTS_DESIRED objects. Future releases may make it dynamically sized. 

The memory pool will allocate space for NUM_ELEMENTS_DESIRED elements of type TYPE. To request space for one object call

TYPE* address_of_type_element = mp->alloc();
 
 This will return the address of a variable of type TYPE. That variable can be used at will. When no longer needed the space can be regiven to the memory pool by

 mp->free(address_of_type_element);

 That address will become available in the pool for future use.

 Delete the pool with delete mp;


 The implementation is thread safe. Multiple threads can call alloc/free at will and will receive or give back their memory location correctly.
 
 The main function contains a series of functionality and performance tests. I do not have VS15+ on my system and did not have time to go through the process of properly installing google test or bench.
 It is not something I regularly use, but if this constitues a deal breaker I can post an update with google test. Since requirements imply it is optional I am skipping it for now. 

 Implementation notes:

	#1 - Performance 
		alloc() is O(1) time
		free() is O(1) time
        This should give very good performance overall from an algorithmic perspective.
		
	#2 - Space
		If the size of an object (the TYPE) is smaller than the size of a pointer on your system then there will be some extra unnecessary used space. Each element in the pool will occupy a minimum 
		of sizeof(TYPE*) on the system in question. So if the list stores char variables on a 32 bit system there will be 4 bytes allocated per char or 4x extra space in the pool. This is a tradeoff
		for O(1) performance for both free() and alloc(). For large objects (larger or equal to the pointer size) there will be no extra space allocated for the pool.
		There is a corner case where someone may try to free() an address that is already free. There is a bitfield in the MemoryPool that keeps track of all free positions and helps make sure that free() does not 
		react to such an attempt to free an already free address. If this bitfield would not be there a free() to an already free address would corrupt the data structure. This bitfield consumes 1 bit
		per element in the memory pool. This means a theoretical value of O(N/8) = O(N) bytes extra. If the environment can ensure no invalid calls to free are made this bitfield and the respective check can be removed. 
		As is we have O(N) memory, or more exactly max(pointer size, object size) *  NUM_ELEMENTS_DESIRED +  NUM_ELEMENTS_DESIRED/8.
		 	  
  #3 - How it works:
	Upon calling the constructor the MemoryPool object will allocate space for NUM_ELEMENTS_DESIRED of type TYPE in a contiguous range of memory using "new". If the object TYPE has size less than the pointer size
	then space will be allocated for NUM_ELEMENTS_DESIRED pointers. This space is where data will be stored. It is reffered to as "pool" in the code. In the object pool[i] will contain the space for element number i.
	In order to keep track of the free regions/elements I am using a technique called a free list. This is a linked list that is stored in place in the actual memory pool. Each element of type "TYPE" from the pool 
	will have inside it the address of the "next" element to be given by alloc. The last free element will point to nullptr. References to the first and last elements in this linked list are permanently held in the
	data structure. Starting from the start of the list and following the "next" pointer until null will traverse the entire list of free elements. Alloc() will return the address of the head of the list to the caller 
	and remove it from the free list. Free() will append the element at the freed address to the end of the free list. This implementation was chosen for the O(1) performance for both alloc and free which I consider is most elegant.
	 Other implementations exist that have O(1) for either free() or alloc() and O(N) for the other one. MemoryPools perform differently based on what they are used for. Depending on the size of the objects and the patterns of calls to 
	 alloc and free different implementations may have better or worse performance and consume more or less memory.
	 Because each element of type TYPE stores an address to the next free element to be given by alloc this adds the requirement that the elments have space to store a pointer within them. If one were to use this implementation mainly
	 to store char variables on a 64 bit system the implementation is wasteful of space as it will allocate more than 8x the amount of space actually required. It would however be fast for a large pool.
	 I could have used a bitfield where I set bit[i] to 1 or 0 if an element is free or not. This would have had O(1) free and O(N) alloc with only N/8 extra space where N is the maximum number of elements of the pool. With some tricks 
	 the O(N) search for a free spot by alloc() could have been made fast (say by using AVX-512 instructions, maybe multithreaded search if the pool is huge, multiple entry points with fill count, etc). For small pools this O(N) search may
	 be faster in practice than linked list traverasal for the current implementation. 
	 

	 #4 - Tests
	 The main function of this project runs a series of tests designed to check for correct functionality and measure performance. On a basic laptop I was able to get ~thousands of alloc/free operations per second.
	 I've added performance tests for the standard new/delete allocation mode for comparison.  

	 #5 - Final notes:
		Memory regions are returnet with random data within them (similar to malloc). The functionality can easily be made to zero the given memory if desired.
		Someone malitious may cal "delete" on one of the returned pointers from alloc(). This may cause the program to crash. 
	 
  
