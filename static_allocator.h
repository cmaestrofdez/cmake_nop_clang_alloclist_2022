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
#include <cstdint>
#include <vector>
#include <memory>
#include <iostream>
#include <optional>
#include <assert.h>
#include <ostream>
#include <list>
#include <array>
//#include "allocs_examples.h"
namespace memory {


	template <class F, class Tuple,  std::size_t  ...Is>
	constexpr decltype(auto) mapvector_impl(F&& f,  Tuple&& tpl,  std::index_sequence<Is...>) { 
		return   std::vector<std::size_t>  { f(std::get<Is>(tpl))... };
	}
	template <class F, std::size_t  ...Is>
	 constexpr decltype(auto) mapvector_impl(F&& f, std::index_sequence<Is...>) { 
		 return   std::vector<std::size_t>  { f(Is)... };
	} 
	template <class F, std::size_t N>
	constexpr  decltype(auto) mapvector(F&& f, std::integral_constant<std::size_t, N>) {
		return mapvector_impl(std::forward<F>(f), std::make_index_sequence<N>{});
	};
	template <class F, class Tuple  >
	constexpr  decltype(auto) mapvector(F&& f, Tuple&& t) { 
		return mapvector_impl(std::forward<F>(f), std::forward<Tuple>(t), std::make_index_sequence<std::tuple_size<std::remove_reference_t<Tuple>>::value>{}); 
	};
	template <class Tuple, std::size_t  ...Is>
	auto  to_vector_impl(Tuple&& tpl, std::index_sequence<Is...>) {
		return std::vector{ std::get<Is>(tpl)... };
	}
	template <class Tuple, std::size_t Start = 0, std::size_t End = std::tuple_size<Tuple>::value>
	auto to_vector(Tuple&& tpl) {
		constexpr static std::size_t tuple_size = std::tuple_size<Tuple>::value;
		return to_vector_impl(std::forward<Tuple>(tpl), std::make_index_sequence<End - Start>{});

	}
	/*
	
	std::tuple num_nodes_tuple = std::make_tuple(10, 20, 30);
			std::tuple payloadsize_tuple = std::make_tuple(4, 8, 16);
			for (auto const& [payload, numnodes] : zipper{ std::move(mapvector([](const auto& i)->std::size_t {return i * 2; }, payloadsize_tuple)),std::move(mapvector([](const auto& i)->std::size_t {return i * 2; }, num_nodes_tuple)) }) {
			*/







	namespace zip_iterator::detail { };
	


	template<class IterT0, class IterT1>
	class zipper_iterator {
	public:
		using iterator_category = std::bidirectional_iterator_tag;
		using iterator_category = std::bidirectional_iterator_tag;
		using difference_type = std::ptrdiff_t;
		//using value_type = xor_node;
		//using pointer = xor_node*;  // or also value_type*
		//using reference = xor_node&;  // or also value_type&
		using type_iter0 = typename std::iterator_traits<IterT0>::value_type;
		using type_iter1 = typename std::iterator_traits<IterT1>::value_type;
		using value_type = std::pair<type_iter0, type_iter1>;
		zipper_iterator(IterT0& it0, IterT1& it1) noexcept : _it0(it0), _it1(it1){}
		value_type operator*() {
		 
			return { *_it0, *_it1 };
		}

		zipper_iterator& operator++() {
			_it0++;
			_it1++;
			return *this;
		}

		// Postfix increment
		zipper_iterator operator++(int) {
			zipper_iterator tmp = *this;
			++(*this);
			return tmp;
		}
		zipper_iterator& operator--() {
			_it0--;
			_it1--;
			return *this;
		}

		// Postfix increment
		zipper_iterator operator--(int) {
			zipper_iterator tmp = *this;
			--(*this);
			return tmp;
		}
		// return std::addressof(other.t) == std::addressof(t) && other.i == i;

		friend bool operator== (const zipper_iterator& a, const zipper_iterator& b) { 
			return a._it0 == b._it0 && a._it1 == b._it1;
		};
		friend bool operator!= (const zipper_iterator& a, const zipper_iterator& b) { 
			return a._it0 != b._it0 && a._it1 != b._it1;
		};
	private:
		IterT0 _it0;
		IterT1 _it1;
	};

	template <typename T>
	using select_iterator_for = std::conditional_t<std::is_const_v<std::remove_reference_t<T>>,
		typename std::decay_t<T>::const_iterator,
		typename std::decay_t<T>::iterator>;


	template<typename U, typename V >
	class zipper {
	public:
		using zip_iter_type_U = select_iterator_for<U>;
		using zip_iter_type_V = select_iterator_for<V>;
		using zip_type = zipper_iterator<zip_iter_type_U, zip_iter_type_V>;
		zipper() = default;
		zipper(U&& u, V&& v) : _u{ u }, _v{ v } {}

		auto begin()->zip_type {
			zip_iter_type_U iter0 = std::begin(_u);
			zip_iter_type_V iter1 = std::begin(_v);
			return  { iter0, iter1 };
		 
		};
		auto end()->zip_type {
			zip_iter_type_U iter0 = std::end(_u);
			zip_iter_type_V iter1 = std::end(_v);
			return  { iter0, iter1 };
		};
		
		//  auto end()->zip_type{};
		U _u;
		V _v;
	};






//https://github.com/foonathan/memory/blob/main/include/foonathan/memory/static_allocator.hpp
//	en realated de este link hay mas cosas importantes
//https://codereview.stackexchange.com/questions/225381/static-block-memory-allocator
	using static_block_datastorage = memory::DataStorage<std::byte, 1024>;

	/*
	usa memory::DataStorage<T, N, B> para obtener memroia de la stack.
	la mantiene durante la vida  de PU.
	cada vez que se pide memoria en bytes usando el allocate()  se a�ade la memoria
	pedida al la stack. los nodos/bloques almacenados por la stack son de tama�o variable.
	la deallocation no se produce. la memoria es gestionada en la clase
	*/
	
	class static_allocator {
	public:
		
		static_allocator() = default;
		// usa el storage lo mete en la stack, 
		template<typename T, size_t N, size_t B>
		explicit static_allocator(memory::DataStorage<T, N, B>& storage) noexcept :
			_stack(mem_stack()),
			_start{ storage.mm },
			_size_total{ memory::DataStorage<T, N, B>::size_total },
			_current{ storage.mm }, 
			_end{ storage.mm + memory::DataStorage<T, N, B>::size_total }{
		
		}
		~static_allocator() {}
		// usa una stack de nodos no fijos. de tama�o no fijo
		// usa size tomando un nodo de tamma�o variable size
		void*  allocate_node(std::size_t size, const std::size_t alignment= memory::align::cache_line){
			
			if (alignment == memory::align::cache_line) {
				std::size_t offset = memory::align::compute_disalign(reinterpret_cast<void*>(_current), alignment);
				size += offset;
			}
			else {
				bool is_align = memory::align::is_alignment(size);
				if (!is_align) {
					size = memory::align::next_power2((std::uint32_t)size);
				}
			}
				 
			_current += size;
			 
			_current_size += size;
			_stack.push(_current);
			return _stack.top()._ptr;
		}
		// no ha deallocation
		void  deallocate_node(void*, std::size_t, std::size_t alignement=0){}
		// retorna  los bytes que quedan en la stack
		std::size_t   capacity_rest() const {
			return _size_total - _current_size;
		}
	private:
		 
		mem_stack _stack;
		std::size_t _size_total{ 0 };
		std::size_t _current_size{ 0 };
		const std::byte* _start  { nullptr };
		std::byte*		 _current{ nullptr };
		const std::byte* _end    { nullptr };

	}; 


	template< >
	class tiny_allocator_traits < static_allocator  > {
	public:
		using allocator_type = static_allocator;
		using is_block_allocator = std::false_type;
		static void* allocate(allocator_type& allocate, std::size_t size)  noexcept {
			return allocate.allocate_node(size);
		}
		static void deallocate(allocator_type& allocate, void* ptr, std::size_t size)noexcept {
			allocate.deallocate_node(ptr, size);
		}
		static void* allocate_array(allocator_type& allocate, std::size_t size) noexcept {
			return allocate.allocate_node(size);
		}
		static void* deallocate_array(allocator_type& allocate, void* ptr, std::size_t numobjs) noexcept {}


		static std::size_t  capacity_rest(allocator_type& allocate)noexcept {
			return allocate.capacity_rest();
		}
		/*tengo que a�adir mas cosas... necesito saber si hay un
			size max
			lo que le resta para  estar exhausted.
			el alineamiento*/

	private:
	};


	/*
	* 
	*/

	/*
	*  gestiona la memeoria aportada estaticamente por memory::DataStorage<T, N, B>
	*	son blockes fijos.  definidos en el block_size en  el constructor
	*   el constructor se encargara de almacenar asociar blockes en los nodos de la lista
	*	block size esta en bytes.
	* 
	* 
	* 
	* 
	
	*/

	template<class List>
	class static_allocator_fixed_sized {
	public:
		static_allocator_fixed_sized() = delete; 
		template< typename T, size_t N, size_t B>
		constexpr explicit static_allocator_fixed_sized(memory::DataStorage<T, N, B>& storage )  noexcept: _list(List()),_block_size(DataStorage<T, N, B>::block_size),_size_total(memory::DataStorage<T, N, B>::size_total){
			std::byte* ptr_i = storage.mm;
		 
			std::size_t numblockstemps = DataStorage<T, N, B>::num_blocks;
			 
			for (auto i = 0; i < numblockstemps; i++) {
				_list._insert(ptr_i, numblockstemps - i - 1);
				/*std::cout <<" "<< i <<" " << "\n";*/ 
				ptr_i += _block_size;
			}
			_current_size = 0;
			//std::cout << " " << "\n";
		}
		~static_allocator_fixed_sized() {}
		static_allocator_fixed_sized(static_allocator_fixed_sized<List>&& other) {
			_current_size = other._current_size;
			other._current_size = 0;
			_list = std::move(other._list);
			_size_total = other._size_total;
			
			_block_size = other._block_size;
			other._size_total = 0;
			other._block_size = 0;
				
			 
		}
		void* allocate_node(/*std::size_t size, const std::size_t alignment = memory::align::cache_line*/) { 
				_current_size += _block_size;
				return list_trait<List>::allocate_node(_list);

		}
		void  deallocate_node(void*, std::size_t, std::size_t alignement = 0) {}

		/*
		* 
		* return the rest capacity in the static memory.
		* 
		*/
		std::size_t capacity_rest()const{
			return _size_total - _current_size;
		}
		std::size_t _size_total{ 0 };
		std::size_t _current_size{ 0 };
		List _list;
	private:
		
		std::size_t _block_size{ 0 };
	};


	template< class List >
	class tiny_allocator_traits < static_allocator_fixed_sized<List> > {
	public:
		using allocator_type = static_allocator_fixed_sized<List>;
		using is_block_allocator = std::false_type;
		static void* allocate_node(allocator_type& allocate, std::size_t size)  noexcept {
			return allocate.allocate_node();
		}
		static void deallocate_node(allocator_type& allocate, void* ptr, std::size_t size)noexcept {
			allocate.deallocate_node(ptr, size);
		}
		static void* allocate_array(allocator_type& allocate, std::size_t size) noexcept {
			return allocate.allocate_node();
		}
		static void* deallocate_array(allocator_type& allocate, void* ptr, std::size_t numobjs) noexcept {}


		static std::size_t  capacity_rest(allocator_type& allocate)noexcept {
			return allocate.capacity_rest();
		}
		/*tengo que a�adir mas cosas... necesito saber si hay un
			size max
			lo que le resta para  estar exhausted.
			el alineamiento*/

	private:
	};
	

















	template<class Allocator>
	class align_allocator {

	public:
		using allocator_type = Allocator;
		using has_fallback_allocator = typename tiny_allocator_traits< Allocator >::has_fallback_allocator;
		align_allocator(std::size_t min_alignement)  noexcept : _allocator(allocator_type()), _min_alignement(min_alignement) {}
		
		void* allocate_node(std::size_t size, std::size_t alignement) {
			std::size_t a = get_alignement(alignement); 
			return tiny_allocator_traits<Allocator>::allocate_node(get_allocator(), 0);;
		}
		void  deallocate_node(void*ptr, std::size_t size) {
			tiny_allocator_traits<Allocator>::deallocate_node(get_allocator(), ptr, size);
		 
		}
		void* allocate_array(std::size_t count, std::size_t size, std::size_t alignement) {
			std::size_t a = get_alignement(alignement);
			
			return tiny_allocator_traits<Allocator>::allocate_array(get_allocator(), count );
		}
		void  deallocate_array(void* ptr, std::size_t count) {
			 tiny_allocator_traits<Allocator>::deallocate_array(get_allocator(), ptr, count);

		}
		template< typename std::enable_if < has_fallback_allocator{} >    >
		void* try_allocate(std::size_t size, std::size_t alignement) {
			std::size_t newalignement = get_alignement(alignement); 
			return tiny_allocator_traits<Allocator>::try_allocate(size, newalignement);
		}
		template< typename std::enable_if < has_fallback_allocator{} > >
		void   try_deallocate(void* ptr, std::size_t size) {
			 
			return tiny_allocator_traits<Allocator>::try_deallocate(size, newalignement);
		}
		
		auto get_alignement(std::size_t alignement)const { return  _min_alignement > alignement ? _min_alignement : alignement; }
		allocator_type& get_allocator()const {
			return _allocator;
		}
		allocator_type& get_allocator(){
			return _allocator;
		}
		std::size_t min_alignement()const {
			return _min_alignement;
		}
	private:
		allocator_type  _allocator;
		std::size_t _min_alignement;
	};




	template< class Allocator >
	class tiny_allocator_traits < align_allocator<Allocator> > {
	public:
		using allocator_type = align_allocator<Allocator>;
		using is_block_allocator = std::false_type;
		using has_fallback_allocator = std::false_type;
		// si el allocator que el align allocator tiene que tener un fallback allocator  
		using has_fallback_allocator_wrapped = typename tiny_allocator_traits< Allocator >::has_fallback_allocator;
		static void* allocate_node(allocator_type& allocate, std::size_t size)  noexcept {
			return allocate.allocate_node(size, allocate.min_alignement());
		}
		static void deallocate_node(allocator_type& allocate, void* ptr, std::size_t size)noexcept {
			allocate.deallocate_node(ptr, size);
		}
		static void* allocate_array(allocator_type& allocate, std::size_t count, std::size_t size) noexcept { 
			return allocate.allocate_array(count, size, allocate.min_alignement());
		}
		static  void deallocate_array(allocator_type& allocate, void* ptr, std::size_t count) noexcept {
			allocate.deallocate_array(  ptr,   count);
		}


		static std::size_t  capacity_rest(allocator_type& allocate)noexcept {
			return allocate.capacity_rest();
		}
		template< typename std::enable_if < has_fallback_allocator{}&& has_fallback_allocator_wrapped{} > >
		static void* try_allocate(allocator_type& allocate, std::size_t size, std::size_t alignement) {
			std::size_t newalignement = get_alignement(alignement);
			return tiny_allocator_traits<Allocator>::try_allocate(size, newalignement);
		}
		template< typename std::enable_if < has_fallback_allocator{} && has_fallback_allocator_wrapped{} > >
		static  void   try_deallocate(allocator_type& allocate, void* ptr, std::size_t size) {

			return tiny_allocator_traits<Allocator>::try_deallocate(size, newalignement);
		}


	private:
	};





























	static
		void TEST_allocator_static() {

		using namespace  memory::sugar;
		const std::size_t s = 1_KiB;
		using DataStorage1024 = memory::DataStorage< >;
		DataStorage1024 data = DataStorage1024();
		static_allocator  allocmem(data);
		allocmem.allocate_node(1);
		const std::size_t  ss = allocmem.capacity_rest();
		////instance.allocate_node();
		std::cout << " " << "\n";

	}

	constexpr auto getdd() { return std::size_t(1); }

	static
		void TEST_allocator_static_trait() {
			if(0){
				using namespace  memory::sugar;
				const std::size_t s = 1_KiB;
				using DataStorage1024 = memory::DataStorage< >;
				DataStorage1024 data = DataStorage1024();
				static_allocator  allocmem(data);
				std::size_t size = tiny_allocator_traits<static_allocator>::capacity_rest(allocmem);
				tiny_allocator_traits<static_allocator>::allocate(allocmem, 1);
				std::size_t size1 = tiny_allocator_traits<static_allocator>::capacity_rest(allocmem);
				//assert(size == tiny_allocator_traits<static_allocator>::capacity_rest(allocmem) - 1);
				std::cout << " " << "\n";
			}
			if (0) {
				using namespace  memory::sugar;
				const std::size_t s = 1_KiB;
				using DataStorage1024 = memory::DataStorage< >;
				DataStorage1024 data = DataStorage1024();
				static_allocator  allocmem(data);
				std::size_t size = tiny_allocator_traits<static_allocator>::capacity_rest(allocmem);
				while (tiny_allocator_traits<static_allocator>::capacity_rest(allocmem) != 0)
				{
					tiny_allocator_traits<static_allocator>::allocate(allocmem, 1);
				}
			}
			std::cout << " " << "\n";
			
	
		}

	

	static void TEST_allocator_static_fixed_size(){
		 
		if(0){ 
			// move constructor/move asignation
			using namespace  memory::sugar;

			constexpr std::size_t block_size = (sizeof(float) + list_trait<small_list_simpl<std::byte>>::size_of_nodelist);
			using DataStorage1024 = memory::DataStorage< std::byte, block_size * 16, block_size >;
			std::cout << " " << "\n";

			DataStorage1024 data = DataStorage1024();
			std::size_t size = 1;
			static_allocator_fixed_sized<memory::small_list_simpl<std::byte>>  allocmem(data );
			static_allocator_fixed_sized<memory::small_list_simpl<std::byte>>   mov_alloc(std::move(allocmem));
			std::cout << " " << "\n";
		}
		if(0){
			using namespace  memory::sugar;
			 
			constexpr std::size_t block_size = (sizeof(float) + list_trait<small_list_simpl<std::byte>>::size_of_nodelist);
			using DataStorage1024 = memory::DataStorage< std::byte, block_size*2, block_size >;
			std::cout << " " << "\n";
			 
		 	DataStorage1024 data = DataStorage1024();
			std::size_t size = 1;
			static_allocator_fixed_sized<memory::small_list_simpl<std::byte>>  allocmem(data );
			
			void * ptr =  	allocmem.allocate_node( );
		std::size_t current_size = allocmem.capacity_rest();
			*reinterpret_cast<uint32_t*>(ptr) = 123;
			memory::small_list_simpl<std::byte>::block_header* node0 = reinterpret_cast<memory::small_list_simpl<std::byte>::block_header*>(reinterpret_cast<std::byte*>(ptr) + 4 -36);
			assert(*reinterpret_cast<uint32_t*>(node0->_ptr) == 123);
		 

			ptr = allocmem.allocate_node();
			*reinterpret_cast<uint32_t*>(ptr) = 124; 
			memory::small_list_simpl<std::byte>::block_header* node1 = reinterpret_cast<memory::small_list_simpl<std::byte>::block_header*>(reinterpret_cast<std::byte*>(ptr) + 4 -36);

			assert(*reinterpret_cast<uint32_t*>(node1->_ptr) == 124);
			current_size = allocmem.capacity_rest();
			/*ptr = allocmem.allocate_node();
			*reinterpret_cast<uint32_t*>(ptr) = 125;*/
				 
			
			//std::size_t iniptrsize = sizeof(memory::small_list_simpl<std::byte>);
			//// std::byte * byteptr =  (std::byte*)(reinterpret_cast<std::byte*>(ptr) - reinterpret_cast<std::byte*>(memory::small_list_simpl<std::byte>::size_block_header + memory::small_list_simpl<std::byte>::size_block_header+4));
			//memory::small_list_simpl<std::byte>::block_header* byteptr = (memory::small_list_simpl<std::byte>::block_header*)
			//	(reinterpret_cast<std::byte*>(ptr) - reinterpret_cast<std::byte*>(memory::small_list_simpl<std::byte>::size_block_header + memory::small_list_simpl<std::byte>::size_block_header +4  ));
			 std::cout << " " << "\n";
		}
		if (0) { // simple test for zipper


			std::tuple tpl = std::make_tuple(3, 4, 5);
			std::vector v0 = mapvector([](const auto& i)->std::size_t {return i * 2; }, tpl);
			std::vector v1 = mapvector([](const auto& i)->std::size_t {return i * 2; }, tpl);
			zipper zi = { std::move(mapvector([](const auto& i)->std::size_t {return i * 2; }, tpl)),std::move(mapvector([](const auto& i)->std::size_t {return i * 2; }, tpl)) };


			for (auto it = zi.begin(); it != zi.end(); it++) {
				auto const& [ui32, ui32b] = *it;
				std::cout << " " << ui32 << " " << ui32b << "\n";
			}
			for (auto e : zi) {
				std::cout << " " << "\n";
			}
			for (auto const& [ui32, ui32b] : zipper{ std::move(mapvector([](const auto& i)->std::size_t {return i * 2; }, tpl)),std::move(mapvector([](const auto& i)->std::size_t {return i * 2; }, tpl)) }) {

				std::cout << " " << ui32 << " " << ui32b << "\n";
			}

			std::cout << " " << "\n";

		}
		{
			
			
			
			if(0){
				 
				constexpr std::size_t block_size = (sizeof(float) * getdd() + list_trait<small_list_simpl<std::byte>>::size_of_nodelist);
				constexpr std::size_t num_nodes = 16;
				memory::DataStorage< std::byte, block_size* num_nodes, block_size > data{};
				{
					static_allocator_fixed_sized<memory::small_list_simpl<std::byte>>  allocmem(data);
					std::size_t num_Nodes_allocated = 0;
					while (allocmem.capacity_rest() != 0)
					{
						allocmem.allocate_node();
						num_Nodes_allocated++;
					}
					assert(num_Nodes_allocated == 16);
				}

			}

			if (0) {

				constexpr std::size_t block_size = (sizeof(float) * 8 + list_trait<small_list_simpl<std::byte>>::size_of_nodelist);
				constexpr std::size_t num_nodes = 32;
				memory::DataStorage< std::byte, block_size* num_nodes, block_size > data{};
				{
					static_allocator_fixed_sized<memory::small_list_simpl<std::byte>>  allocmem(data);
					std::size_t num_Nodes_allocated = 0;
					while (allocmem.capacity_rest() != 0)
					{
						allocmem.allocate_node();
						num_Nodes_allocated++;
					}
					assert(num_Nodes_allocated == 32);
				}
			}
			

			if (0) {

				constexpr std::size_t block_size = (sizeof(float) * 8 + list_trait<small_list_simpl<std::byte>>::size_of_nodelist);
				constexpr std::size_t num_nodes = 64;
				memory::DataStorage< std::byte, block_size* num_nodes, block_size > data{};
				{
					static_allocator_fixed_sized<memory::small_list_simpl<std::byte>>  allocmem(data);
					std::size_t num_Nodes_allocated = 0;
					while (allocmem.capacity_rest() != 0)
					{
						allocmem.allocate_node();
						num_Nodes_allocated++;
					}
					assert(num_Nodes_allocated == 64);
				}
			}

			if (1) { // allocation static using trait tiny_allocator_traits
				constexpr std::size_t block_size = (sizeof(float) * getdd() + list_trait<small_list_simpl<std::byte>>::size_of_nodelist);
				constexpr std::size_t num_nodes = 64;
				memory::DataStorage< std::byte, block_size* num_nodes, block_size > data{};
				static_allocator_fixed_sized<memory::small_list_simpl<std::byte>>  allocmem(data);
				
				std::size_t num_Nodes_allocated = 0;
				
				while (tiny_allocator_traits<static_allocator_fixed_sized<memory::small_list_simpl<std::byte>>>::capacity_rest(allocmem) != 0)
				{
					tiny_allocator_traits<static_allocator_fixed_sized<memory::small_list_simpl<std::byte>>>::allocate_node(allocmem, 0);
					num_Nodes_allocated++;
				}
				assert(num_Nodes_allocated == 64);


			 }
			std::cout << " " << "\n";
			 
			

		}

	}

	static void TEST_align_allocator() {
		if (0) { // this a std wrapper  align_allocator  + HeapAllocator
			 
			HeapAllocator<std::byte> heap;
			/*tengo que probar pero tengo que a�adir los tiny_allocator_traits<HeapAllocator<std::byte> >  a ver que tal funcionan*/
			align_allocator<HeapAllocator<std::byte>> allocalign(4);
			void*ptr = allocalign.allocate_node(4, 4);
			 allocalign.deallocate_node(ptr, 4);
			 const std::size_t nelements_array = 4;
			 const std::size_t nbytes_per_elements = 4;
			 void* ptrarray = allocalign.allocate_array(nelements_array, nbytes_per_elements, 4);
			 allocalign.deallocate_array(ptrarray,0);

			
			std::cout << " " << "\n";
		}
		if(0){
			// align_allocator + StackAllocator aka malloc_allocator
			StackAllocator<std::byte> _stackalloc;
			align_allocator<StackAllocator<std::byte>> allocalign(4);
			void* ptr = allocalign.allocate_node(4, 4);
			allocalign.deallocate_node(ptr, 4);
			const std::size_t nelements_array = 4;
			const std::size_t nbytes_per_elements = 4;
			void* ptrarray = allocalign.allocate_array(nelements_array, nbytes_per_elements, 4);
			allocalign.deallocate_array(ptrarray, nelements_array);
			std::cout << " " << "\n";
		
		}
		if (1) {
			using allocator_type = align_allocator<StackAllocator<std::byte>>;
			align_allocator<StackAllocator<std::byte>> allocalign(4);
			void *ptr = tiny_allocator_traits<allocator_type>::allocate_node(allocalign, 4);
			tiny_allocator_traits<allocator_type>::deallocate_node(allocalign, ptr, 4);
			const std::size_t nelements_array = 4;
			const std::size_t nbytes_per_elements = 4;
			 
			void* ptrarray = tiny_allocator_traits<allocator_type>::allocate_array(allocalign, nelements_array, nbytes_per_elements);
			tiny_allocator_traits<allocator_type>::deallocate_array(allocalign, ptrarray, nelements_array);
			 
		
			mirar si el fallback allocator existe si los trr_allocators fucntionan!
				/*	*/
			std::cout << " " << "\n";
		}
		std::cout << " " << "\n";

	}
	
}
