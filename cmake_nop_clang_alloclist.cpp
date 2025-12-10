// Copyright (C) 2025 cmfdez
// 
// This file is part of cmake_nop_clang_alloclist_2022.
// 
// cmake_nop_clang_alloclist_2022 is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
// 
// cmake_nop_clang_alloclist_2022 is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
// 
// You should have received a copy of the GNU General Public License
// along with cmake_nop_clang_alloclist_2022.  If not, see <https://www.gnu.org/licenses/>.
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
