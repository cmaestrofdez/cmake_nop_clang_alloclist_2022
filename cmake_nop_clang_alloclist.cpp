// cmake_nop_clang_alloclist.cpp : Defines the entry point for the application.
//

#include "cmake_nop_clang_alloclist.h"


int main()
{
	memory::TEST_align_allocator();
//	memory::main_small_list();
	// memory::TEST_allocator_static_fixed_size();
// 	using DataStorage1024 = memory::DataStorage<std::byte, 1024>;
	/*static_allocator static_alloc(DataStorage1024());*/
	 
	return 0;
}
