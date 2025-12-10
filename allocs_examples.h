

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


namespace memory {
	


	namespace  align {
		constexpr static std::size_t min_alignment = alignof(std::byte);
		constexpr static std::size_t max_alignment = alignof(std::max_align_t);
		constexpr static std::size_t cache_line = std::hardware_destructive_interference_size;
		bool is_power2(uint32_t x) {
			return (x & (x - 1)) == 0;
		}
		/*
		* return true si el mem esta alineado es pow2
		*/
		bool static is_alignment(std::size_t alignment) {
			return alignment && (alignment & (alignment - 1)) == 0;
		}
		std::size_t compute_disalign(void* addr, std::size_t alignment) {
			std::uintptr_t  iaddr = reinterpret_cast<std::uintptr_t>(addr);
			std::size_t dif = iaddr & (alignment - 1);
			return dif == 0 ? 0 : (alignment - dif);
		}
		bool static is_alignment(void *ptr, std::size_t alignment){
			return (reinterpret_cast<std::uintptr_t>(ptr)) % alignment == 0;
		}
		inline static uint64_t next_power2(uint64_t x) {
			x--;
			x |= x >> 1;
			x |= x >> 2;
			x |= x >> 4;
			x |= x >> 8;
			x |= x >> 16;
			x |= x >> 32;
			return x;
		}
		/*
		* TEST
		* x = 23
		std::uint32_t current_size = memory::align::next_power2((std::uint32_t)x);
		bool ispow =( memory::align::is_power2(current_size)&& current_size > x);
		*/
		inline static uint32_t next_power2(uint32_t x) {
			x--;
			x |= (x >> 1);
			x |= (x >> 2);
			x |= x >> 4;
			x |= x >> 8;
			x |= x >> 16;
			x += 1;
			return x;
		}
	}
	namespace sugar {
		constexpr std::size_t operator"" _KiB(unsigned long long value) noexcept
		{
			return std::size_t(value * 1024);
		}
		constexpr std::size_t operator"" _MiB(unsigned long long value) noexcept
		{
			return std::size_t(value * 1024 * 1024);
		}
		constexpr std::size_t operator"" _GiB(unsigned long long value) noexcept
		{
			return std::size_t(value * 1024 * 1024 * 1024);
		}
	}




	template<typename C = std::byte , size_t N=1024, size_t BLOCK_SIZE = 32>
	struct DataStorage{
		constexpr static size_t size_type = sizeof(C);
		constexpr static size_t size_total = N * sizeof(C);
		constexpr static size_t num_blocks = size_total / BLOCK_SIZE;
		constexpr static size_t block_size=  BLOCK_SIZE;

		// a lo mejor puedo hacer algo recursivo como intervalos que toman el valor inicial y van partiendo...lo he visto en vandermoo
		C mm[N];
		C* operator()() {
			return &mm[N];
		}
		C* operator()() const {
			return &mm[N];
		}
	};

	using DataStorage1024 = DataStorage<std::byte, 1024>;
	template<typename T = std::byte>
	class small_list_simpl {
	public:

		struct block_header {
			block_header* _next;
			std::byte* _ptr;
			size_t _size{ 0 };
			size_t  _data{ 0 };
			~block_header() = default;
			/*block_header(block_header&& other) noexcept = default;
			block_header& operator=(block_header&& other) noexcept = default;*/
		};
		struct mem_block {
			std::byte* _ptr;
			size_t _size;
		};

		static constexpr std::size_t size_of_nodelist = sizeof(block_header);

		
		struct iterator_small_list {
		public:
			using iterator_category = std::input_iterator_tag;
			using difference_type = std::ptrdiff_t;
			using value_type = block_header;
			using pointer = block_header*;  // or also value_type*
			using reference = block_header&;  // or also value_type&
			iterator_small_list(){}
			explicit iterator_small_list(block_header* ptr) :_ptr(ptr) {}
			reference operator*() const { return  *(_ptr); }
			pointer operator->() { return _ptr; }

			
			iterator_small_list& operator++() {
				
				_ptr = _ptr->_next;
				return *this;
			}

			//// Postfix increment
			iterator_small_list  operator++(int) {
				iterator_small_list  tmp = *this;
				++(*this);
				return tmp;
			}
			iterator_small_list& operator--() {
				_ptr--;
				return *this;
			}
			iterator_small_list operator--(int) {
				iterator_small_list   tmp = *this;
				--(*this);
				return tmp;
			}
			friend bool operator== (const iterator_small_list& a, const iterator_small_list& b) { return a._ptr == b._ptr; };
			friend bool operator!= (const iterator_small_list& a, const iterator_small_list& b) { return a._ptr != b._ptr; };
		private:
			block_header* _ptr{ nullptr };
		};
		using iterator_type = small_list_simpl<T>::iterator_small_list;
		using return_type = small_list_simpl<T>::block_header;
		using return_pointer_type = small_list_simpl<T>::block_header*;
		constexpr static size_t size_block_header = sizeof(block_header);
		struct range_small_list {
			range_small_list(small_list_simpl &list)noexcept {}
			range_small_list(small_list_simpl<T>::block_header* start, small_list_simpl<T>::block_header* end)noexcept : _begin_iter_ptr(start), _end_iter_ptr(end){}
			small_list_simpl<T>::block_header* _begin_iter_ptr{nullptr};
			small_list_simpl<T>::block_header* _end_iter_ptr{ nullptr };
			iterator_type& cbegin()const {
				iterator_type i(_begin_iter_ptr);
				return i;
			}
			iterator_type& cend()const {
				iterator_type i(_end_iter_ptr);
				return i;
			}
			iterator_type begin() {
				iterator_type i(_begin_iter_ptr);
				return i;
			}
			iterator_type end() {
				iterator_type i(_end_iter_ptr);
				return i;

			}
		};
		

		template<size_t N, size_t B>
		explicit small_list_simpl(DataStorage<T, N, B>& data) : ptr(data.mm)  {
			std::byte* ptr_i = ptr;
			_block_size = DataStorage<std::byte, N, B>::block_size;
			for (auto i = 0; i < DataStorage<std::byte, N, B>::num_blocks; i++) {
				_insert(ptr_i, DataStorage<std::byte, N, B>::num_blocks - i-1);
				ptr_i += DataStorage<std::byte, N, B>::block_size;
			}
		}
		explicit small_list_simpl(){}
		// 	std::byte* ptr{ nullptr };
		/*std::size_t _block_size;
		small_list_simpl::block_header* _head{ nullptr };
		small_list_simpl::block_header* _end{ nullptr };
		std::size_t _num_nodes{ 0 };
		std::size_t _current_block_idx{ 0 };*/
		//  : /*_block_size(other._block_size), _head{other._head}, _end(other._end)*//*, _num_nodes(other._num_nodes), _current_block_idx(other._current_block_idx)*/
		small_list_simpl(small_list_simpl&& other)noexcept{
			 
		}
		small_list_simpl& operator=(small_list_simpl && other)noexcept {
			small_list_simpl t;// (std::move(other));
			_block_size = other._block_size;
			_head = other._head;
			_end = other._end;
			_num_nodes = other._num_nodes;
			_current_block_idx = other._current_block_idx;
			
			return *this;
		}
		
		bool empty()const{
			return  (_current_block_idx == 0);
		}
		small_list_simpl(const small_list_simpl& list) {
			ptr = list.ptr;
			/*_block_size = list._block_size;
			_head = list._head;*/
		}
		 
		void _insert(std::byte* ptr, int i) {
			 small_list_simpl::block_header* ptr_node = reinterpret_cast<small_list_simpl::block_header*>(ptr);
			// small_list_simpl::block_header* ptr_node  =  new (&ptr) small_list_simpl::block_header();
			if (_end == nullptr) { _end = ptr_node; }

			std::byte* ptr_start = ptr + size_block_header;
			ptr_node->_data = i;
			ptr_node->_ptr = ptr_start;
			ptr_node->_size = _block_size - size_block_header ;
			if (_head == nullptr) {
				_head = ptr_node;
				_num_nodes++;
				return;
			}
			ptr_node->_next = _head;
			_head = ptr_node;
			_num_nodes++;
		}

		void* allocate_node()  {
			mem_block mem = get_block(_current_block_idx);
			_current_block_idx++;
			return mem._ptr;
		}
		void deallocate_node(void*ptr){
			block_header* c = _head;
			block_header* cprev = nullptr;
			

			// if fisrt node has a data required
			if ( c->_ptr == ptr) {
				_head = c->_next;
				_num_nodes--;
				return;
			}
			
		 	while (  c->_next!=nullptr) {
		  
				
				if (c->_ptr == ptr) {
					block_header* next = c->_next;
					cprev->_next = next;
					c->_ptr = nullptr;
					_num_nodes--;
					return;
				};
				cprev = c;
				c = c->_next;
				
			}


		}
	
		~small_list_simpl() {}
		bool owner(std::byte* ptr_current ){
			block_header* c = _head;
			while (c->_next!=nullptr)
			{
				std::cout << c->_data << "\n";
				
				
				bool isinarea = (uintptr_t)ptr_current >= (uintptr_t)c->_ptr && (uintptr_t)ptr_current < (uintptr_t)c->_ptr + (uintptr_t)DataStorage1024::size_total;;
				if (isinarea) return true;
				// bool isinarea = (uintptr_t)ptr_current >= (uintptr_t)ptr && (uintptr_t)ptr_current < (uintptr_t)ptr + (uintptr_t)DataStorage1024::size_total;;
				c = c->_next;

			}
			return false;
		}
		block_header* get_block_header(size_t i) const {
			std::size_t cnt = 0;
			block_header* c = _head;
			while (c != nullptr)
			{
				if (cnt == i) {
					return c;
				}
				c = c->_next;
				cnt++;
			}
			return nullptr;
		
		}
		 mem_block get_block(size_t i) const{
			 std::size_t cnt = 0;
			block_header* c = _head;
			while (c != nullptr)
			{
				if (cnt == i) {
					return { _ptr:c->_ptr, _size : c->_size };
				}
				c = c->_next;
				cnt++;
			}
			return { _ptr:nullptr , _size : 0 };
		}
		
		
		 template<class IterIn, class Pred>
		 std::optional<IterIn> find_if(IterIn start,  IterIn end ,  Pred pred) {
			 return find_if_impl(start, end, pred);
		 }

		 template<class IterIn, class Pred>
		 void map(IterIn start, IterIn end, Pred pred) {
			 return map_impl(start, end, pred);
		 }
		 

		 bool is_exhausted() const {
			 
			 return _num_nodes == _current_block_idx;
		 }

	
		 
		 auto find_if(){}
		 block_header* merge_nodes(std::size_t n ){
			
			 assert(_num_nodes  >= _current_block_idx + n);
			 block_header* currentptr{ nullptr };
		 //https://stackoverflow.com/questions/72052572/illegal-instruction-occur-while-using-pointer-and-reference
			// quizas poniendo la referencia? quien lo sabe!
			 block_header* targetptr{ nullptr };
			 currentptr =  get_block_header(_current_block_idx);
			 block_header* c = currentptr;
			 std::size_t cnt{ 1 };
			// no delete los nadas.
			//	 solo ponemos a null el campo _ptr
			 while (c!=nullptr)
			 {
				
				  c = c->_next;
				  if (n == cnt) break;
				  c->_ptr = nullptr;
				  cnt++;
				  
				 
				//// varr[cnt] = c;
				 

			 }
			 _current_block_idx += n ;
			 return currentptr;
			 

		 }
		 
		 void * allocate_array(std::size_t n){
			 
			 block_header* block =  merge_nodes(n);
			 return block->_ptr;
		 }
		 inline std::size_t  get_current_block_idx()const {
			 return _current_block_idx;
		 }
		 inline std::size_t  get_num_nodes()const {
			 return _num_nodes;
		 }
		std::byte* ptr{ nullptr };
		std::size_t _block_size;
		small_list_simpl::block_header* _head{ nullptr };
		small_list_simpl::block_header* _end{ nullptr };
		std::size_t _num_nodes{ 0 };
		std::size_t _current_block_idx{ 0 };
	private:
		template<class IterIn, class Pred>
		constexpr std::optional<IterIn>find_if_impl(IterIn start, IterIn end, Pred pred){
			for (; start != end; start++) {
				
				if (pred(*start)) return start;
			}
			return std::nullopt;
		}
		
		template<class IterIn, class Pred>
		void map_impl(IterIn start, IterIn end, Pred pred) {
			for (; start != end; start++) {
				pred(*start); 
			}
		}
	};

	template<typename ...Types>
	auto packed_tuple(Types&& ...types) {
		 return std::tuple<Types...>(std::forward<Types>(types)...);
		
	}
	template<typename T>
	auto  make_iterator_small_list(small_list_simpl<T> &&list) {	
		return   packed_tuple(typename  small_list_simpl<T>::iterator_small_list(list._head), typename  small_list_simpl<T>::iterator_small_list(list._end));
	}


	
	template<typename T>
	class xor_list{
	private:
	public:
		struct xor_node {
			xor_node* link{ nullptr };
			
			std::byte* _ptr{ nullptr }; // beginning for  effective  useful memory
			std::size_t _size{ 0 };   // memeory used
			std::size_t _blocksize{ 0 }; // useful memory 
		};
		static constexpr std::size_t size_of_nodelist = sizeof(xor_node);
		struct iterator_xor_list {
		public:
			using iterator_category = std::bidirectional_iterator_tag;
			using difference_type = std::ptrdiff_t;
			using value_type = xor_node;
			using pointer = xor_node*;  // or also value_type*
			using reference = xor_node&;  // or also value_type&
			
			iterator_xor_list(xor_node* ptr) :_ptr(ptr), _current_node{0}{}
			
			reference operator*() const { return  *(_ptr); }
			pointer operator->() { return _ptr; }
			/*
			xor_node* current = _head;
			xor_node* prev = nullptr;
			xor_node* next;
			while (current!=nullptr)
			{
				std::cout << current->t << "\n";
				next = xor_op(prev, current->link );
				prev = current;
				current = next;
			}*/
			iterator_xor_list & operator++() {
				xor_node* current = _ptr;
				xor_node* prev = nullptr;
				if (_prev != nullptr) {
					prev = _prev;
				}
				xor_node* next;
				next = xor_op(prev, current->link);
				_prev = current;
				_ptr = next;
				_current_node++;
				//if (_current_node >= _num_nodes) {
				//	 // hacemos algo!
				//}
				return *this;
			}

			// Postfix increment
			iterator_xor_list operator++(int) {
				iterator_xor_list  tmp = *this;
				++(*this);
				return tmp;
			}
			iterator_xor_list& operator--() {
				_ptr--; 
			return *this; }
			iterator_xor_list operator--(int) {
				iterator_xor_list   tmp = *this;
				--(*this);
				return tmp;
			}
			friend bool operator== (const iterator_xor_list& a, const iterator_xor_list& b) { return a._ptr == b._ptr; };
			friend bool operator!= (const iterator_xor_list& a, const iterator_xor_list& b) { return a._ptr != b._ptr; };
		private:
			xor_node *_ptr;
			xor_node* _prev{ nullptr };
			std::size_t _num_nodes{ 0 };
			std::size_t _current_node{ 0 };
			

		};


		using use_iterator = std::true_type;
		using iterator_type = iterator_xor_list;
		using return_type = xor_node;
		using return_pointer_type = xor_node*;
		constexpr static size_t size_xornode = sizeof(xor_node);

		

		struct range_xorlist {
			range_xorlist(xor_node* head, xor_node* tail)noexcept : _begin_iter_ptr(head), _end_iter_ptr(tail) {};
			iterator_type&cbegin()const{
				iterator_type i(_begin_iter_ptr);
				return i;
			}
			iterator_type& cend()const {
				iterator_type i(_end_iter_ptr);
				return i;
			}
			iterator_type begin() {
				iterator_type i(_begin_iter_ptr);
				return i;
			}
			iterator_type end(){
				iterator_type i(_end_iter_ptr);
				return i;

			}
			xor_node* _begin_iter_ptr;
			xor_node* _end_iter_ptr;
		};


		/*template<size_t N, size_t B>
		* DataStorage<T, N, B>& data
		explicit small_list_simpl(DataStorage<T, N, B>& data) : ptr(data.mm) {*/
		
		
		xor_list() = default;
		template<size_t N, size_t B>
		xor_list(DataStorage<T, N, B>& data) : _mm(data.mm) {
			
			assert(size_xornode ==32);

			std::byte* ptr_i = _mm;
			_block_size = DataStorage<std::byte, N, B>::block_size;
			_num_blocks = DataStorage<std::byte, N, B>::num_blocks;
			for (auto i = 0; i < DataStorage<std::byte, N, B>::num_blocks; i++) {
				_insert(ptr_i, DataStorage<std::byte, N, B>::num_blocks - i - 1);
				ptr_i += DataStorage<std::byte, N, B>::block_size;
			}
			_head = reinterpret_cast<xor_node*>(_mm);

			_end = reinterpret_cast<xor_node*>(ptr_i- DataStorage<std::byte, N, B>::block_size);
			std::cout << " " << "\n";
		};



		static xor_node* xor_op(xor_node*a, xor_node*b){
			return (xor_node*)((uintptr_t)(a) ^ (uintptr_t)(b));
		}
		void _insert(std::byte *  ptr, std::size_t s){
			xor_node* newnode  = new(ptr)xor_node();
			newnode->_size = s;
			newnode->_ptr = ptr+size_xornode ;
			newnode->_blocksize= _block_size - sizeof(xor_node);
			newnode->link = xor_op(_head, nullptr);
			if (_head) {
				_head->link = xor_op(newnode, xor_op(_head->link, nullptr));
			}
			_tail = _head;
			_head = newnode;
		}
		void push(T t){
			xor_node* newnode = new xor_node();
			newnode->t = t;
			newnode->link = xor_op(_head, nullptr);
			if (_head) {
				_head->link = xor_op(newnode, xor_op(_head->link, nullptr));
			}
			_tail = _head;
			_head = newnode;
		}
		void search() {
			xor_node* current = _head;
			xor_node* prev = nullptr;
			xor_node* next;
			while (current!=nullptr)
			{
				std::cout << current->_size << "\n";
				next = xor_op(prev, current->link );
				prev = current;
				current = next;
			}
		}

		template<class IterIn, class Pred>
		std::optional<IterIn> find_if(IterIn start, IterIn end, Pred pred) {
			return find_if_impl(start, end, pred);
		}
		template<class IterIn, class Pred>
		void map(IterIn start, IterIn end, Pred pred) {
			for (; start != end; start++) {
				pred(*start);
			}
		}
		bool is_exhausted() const {
			return false;
		}
		
		
		xor_node* get_block_header(std::size_t i){
			return  new xor_node;
		}
		

		 inline std::size_t  get_current_block_idx()const {
			 return _current_block_idx;
		 }
		 inline std::size_t  get_num_nodes()const {
			 return _num_nodes;
		 }/*
		std::byte* ptr{ nullptr };
		std::size_t _block_size;*/
		xor_node* get_head()const { return _head; }
		xor_node* get_tail()const { return _tail; }
		std::byte* _mm= nullptr;
		xor_node* _head = nullptr;
		xor_node* _tail= nullptr;
		xor_node* _end{ nullptr };
		std::size_t _block_size{ 0 };
		std::size_t _num_blocks{ 0 };
		std::size_t _current_block_idx{ 0 };
		
		
		
	private:
		template<class IterIn, class Pred>
		constexpr std::optional<IterIn>find_if_impl(IterIn start, IterIn end, Pred pred) {
			for (; start != end; start++) {

				if (pred(*start)) return start;
			}
			return std::nullopt;
		}

		template<class IterIn, class Pred>
		void map_impl(IterIn start, IterIn end, Pred pred) {
			for (; start != end; start++) {
				pred(*start);
			}
		}


		
	};
	// for debugger
	template<typename T>
	std::ostream& operator<<(std::ostream& os, const xor_list<T>::xor_node& dt){
		os << " " << dt.size << "\n";
	}





	namespace detail {



		/*detail::list<xor_list<T>>::begin();
		detail::list<xor_list<T>>::end() : iterator
			detail::list<xor_list<T>>::cbegin();
		detail::list<xor_list<T>>::cend() : iterator
			detail::list_trait<xor_list<T>>::const_pointer
			detail::list<xor_list<T>>::pointer
			detail::list<xor_list<T>>::type
			detail::list<xor_list<T>>::addr_start
			detail::list<small_list<T>>::addr_end
			detail::find_if();
			detail::list<small_list<T>>::find_block_if(list,)
			detail::list<T>::size
			detail::list<T>::is_xor_list
			detail::list<T>::next(node a, node b)->{}*/
			/*detail::list<T>::next(node a)->{}
			next = xor_list<T>::xor_op(prev, current->link);*/
		template<class L >
		struct has_iterator {
			using type = typename L::use_iterator;
		};

		template< template<class>class L, class T>
		auto iterator_begin(L<T> l) {
			typename L<T>::iterator_type iter(l._head);
			return iter;

		}
		template< template<class>class L, class T>
		auto iterator_end(L<T> l) {
			typename L<T>::iterator_type iter(l._tail);
			return iter;
		}

		// detail::list<xor_list<T>>::addr_start
		
		





	};
	template<class IteratorList>
	class list_trait {};

	template<template<typename>class List, typename T>
	struct list_trait <List<T>> {
	public:
		using const_pointer = const T*;
		using pointer = T*;
		using const_reference = const T&;
		using reference = T&;
		using list_type = List<T>;
		using iterator_type = typename List<T>::iterator_type;
		using return_type = typename List<T>::return_type;
		using return_pointer_type = typename  List<T>::return_type*;
		constexpr static  std::size_t size_of_nodelist = List<T>::size_of_nodelist;
		template< class L >
		struct is_xor_list {
			constexpr static bool value = false;
		};
		template<template<typename> class L, typename T >
		struct is_xor_list<L<T>> {
			constexpr static bool value = std::is_same_v<L<T>, xor_list<T>>;;
		};
		template<typename F>
		static auto map(List<T>&& l, F&& f) {
			auto tu = make_iterator(std::forward<List<T> >(l));
			l.map(std::get<0>(tu), std::get<1>(tu), std::forward<F>(f));
		}

		template<class F>
		static auto find_if(List<T> && l , F && f)// ->decltype(std::declval<List<T>>().find_if(),  void())
		{
			
			auto tu = make_iterator(std::forward<List<T> >(l));
			return    l.find_if(std::get<0>(tu), std::get<1>(tu), std::forward<F>(f));
		}
		auto static  prev_node(List<T>& l){
			typename iterator_type iter(l._head);
			return *iter;
		}
		return_pointer_type static current_node(List<T>& l) {
			typename iterator_type iter(l._head);
			std::size_t currentnode = l.get_current_block_idx(); 
			return l.get_block_header(currentnode);
		}
		return_type static next_node(iterator_type &iter) {
			return *iter++;
		}
		return_type static next_node(const iterator_type& iter) {
			return *iter++;
		}
		
		 
		void static insert_nodes(List<T>& l, void *ptr, std::size_t node_size, std::size_t block_size) {
			//inserta nodos en el list . usando la mem 
			// TODO
			std::size_t num = block_size / node_size;
			void* mem = ptr;
			std::byte* current_ptr = static_cast<std::byte*>(mem);
			for (std::size_t i = 0; i < num; i++) {
				std::memset(current_ptr, i, node_size);
				l._insert(current_ptr,i);
				current_ptr = current_ptr + node_size;
				
			 
			}
		}
		/*
			return the rest of capacity in bytes
			 inline std::size_t  get_current_block_idx()const {
			 return _current_block_idx;
		 }
		 List<T>& l
		 inline std::size_t  get_num_nodes()const {
		*/
		static bool is_exhausted(List<T>& l){
			return l.is_exhausted();
		}
		static std::size_t  get_num_nodes(const List<T>& l) {  
			return l.get_num_nodes();
		}
		static std::size_t capacity_rest(List<T>& l)noexcept { 
			std::size_t rest = l.get_num_nodes() - l.get_current_block_idx();; 
			return rest * sizeof(T) * List<T>::size_of_nodelist;;
		}
		static bool empty(List<T>& l) noexcept{
			return l.empty();
		}
		static  void*  allocate_node(List<T>& l) noexcept {
			return l.allocate_node();
		}
		static  void deallocate_node(List<T>& l, void*ptr) noexcept {
			l.deallocate_node(ptr);
		}
		static  void *  allocate_array(List<T>& l, std::size_t n) noexcept {
			return l.allocate_array(n);
		}
		static  void deallocate_array(List<T>& l, void* ptr) noexcept {}
		
		//detail::list<xor_list<T>>::begin()
		auto  static begin(const List<T>& l) {
			return detail::iterator_begin(l);
		}
		auto  static end(const List<T>& l) {
			return detail::iterator_end(l);
		}
	};
	template<typename T>
	auto  make_iterator_xor_list(xor_list<T>&& list) {
		return   packed_tuple(typename  xor_list<T>::iterator_xor_list(list._head), typename  xor_list<T>::iterator_xor_list(list._end));
	}






	template<template<class >class  List, typename T>
	auto  make_iterator( List<T>&& l) {
		
		return packed_tuple(typename list_trait<List<T>>::iterator_type(l._head), typename list_trait<List<T>>::iterator_type(l._end));
			// return   packed_tuple(typename  small_list_simpl<T>::iterator_small_list(list._head), typename  small_list_simpl<T>::iterator_small_list(list._end));
	}



	 


	//todo :: tengo que pensar como hacer  como meter la lista y demas
	//	https ://www.gamedeveloper.com/programming/custom-vector-allocation
	template< typename T >
	class OtroConStaticMemAllocator1  {
	public:

		OtroConStaticMemAllocator1(){}
		template< typename C , size_t N  , size_t B  >
		OtroConStaticMemAllocator1(memory::DataStorage<C ,N,B >& d){
			
			std::size_t s = memory::DataStorage<C, N, B >::size_type;
			std::size_t ss = memory::DataStorage<C, N, B >::num_blocks;
			std::size_t sss = memory::DataStorage<C, N, B >::block_size;
				 
		}
		T* allocate(std::size_t numobjs) {
			return static_cast<T*>(operator new(sizeof(T) * numobjs));;
		}
		void  deallocate(T* p, std::size_t numobjs) {
			operator delete(p);
		}
	};
	/*template< template<typename, size_t, size_t>class DataS, typename T, size_t B, size_t N>
	class OtroConStaticMemAllocator1 <DataS<T, B, N>>{ 
		using DataSourceImpl = DataS<T, B, N>;
		OtroConStaticMemAllocator1(){ }
		T* allocate(std::size_t numobjs) {
			return static_cast<T*>(operator new(sizeof(T) * numobjs));;
		}
		void  deallocate(T* p, std::size_t numobjs) {
			operator delete(p);
		}
		
	};*/
	/*
	
	public:


		template<std::size_t N, std::size_t B>
		explicit OtroConStaticMemAllocator(memory::DataStorage<T, N, B>& data) {};
		T* allocate(std::size_t numobjs) {
			return static_cast<T*>(operator new(sizeof(T) * numobjs));;
		}
		void  deallocate(T* p, std::size_t numobjs) {
			operator delete(p);
		}*/
	template<class Allocator>
	class tiny_allocator_traits {
	public:
		 
	};










	/*
	
	

	template<class Allocator = StackBlockAllocator<std::byte>, class Cache = CacheNop, bool requiredCache = has_cache_v<Cache> && true>
	class mem_arena;
	template<class Allocator, class Cache>
	class mem_arena<Allocator, Cache, true> {
	*/
	//template<class ...T>
	//class mem_pool1;
	//tengo que saber como hacer que sea un mem_arena o un allocator y en cada caso usar una classe instantiation
	//template<typename List, class ...Args>
	//class mem_pool1<List, Args...> { };
	//template<typename List, class... AllocatorOrMemArena>
	//class mem_pool1<List, AllocatorOrMemArena...> { };
	//template<typename List, typename isAllocator  , class  Allocator  >
	//class mem_pool1<List, isAllocator , Allocator> { };
	/*template<typename List, class MemArena>
	class mem_pool1<List, MemArena , > { };*/



//https://github.com/foonathan/memory/blob/main/include/foonathan/memory/memory_pool.hpp


// https://github.com/foonathan/memory/blob/df48e667a4fc98a121d1a83f05e975b835d9a7c3/include/foonathan/memory/memory_arena.hpp#L655
	template<class List, class MemArenaAllocator>
	class mem_pool {
	public: 
		
		using arena_allocator_type = MemArenaAllocator;
		// el node_size es basicamente el tama�o del tipo que tenemos que allocate
		// block size es  la region que allocate en la area, es pasado a la arena
		// que allocated el este tamma�o  
		mem_pool(std::size_t block_size, std::size_t node_size) :_node_size(node_size), _block_size(block_size) , _list(List()), _mem_arena(block_size, node_size){
			bool isali = memory::align::is_alignment(_node_size);
			if(!isali){
				// detail::align::compute_disalign()
				//  if (std::align(a, sizeof(T), p, sz)) mirar esto para a ver si es posible que el node size este alineado
			}
		
		}
		
		mem_pool & operator=(mem_pool&&other){
			// movemos punteros de estructuras.
			// copiamos los node_size, block_size
			// return *this;
			return *this;
		}
		void* allocate_node() {
			
			if (list_trait<List>::empty(_list)) {
				initialize();
			}
		 
			return list_trait<List>::allocate_node(_list);
		}
		void deallocate_node(void* ptr){
				// usamos la list.deallocate();

		}
		void * allocate_array(std::size_t n){
			if (list_trait<List>::empty(_list)) { initialize(); }
			return list_trait<List>::allocate_array(_list, n);;
		}
		void* try_allocate_node() {
			if (list_trait<List>::empty(_list)) { initialize(); }
			if (list_trait<List>::is_exhausted(_list)) return nullptr;
			else {
				
				// aqui usamos la stack avazando _node_size 
				// retornamos el ptr de inicion list.allocate_node()
				return list_trait<List>::allocate_node(_list);
			}
		}
		bool try_deallocate_node(void * ptr) {
			// buscamos si esta en la region que el arena tiene arena.owns(ptr)
			// si lo esta entonces llamamos a list a deallocate
			// si no lo esta retornamos un nullptr
			return false;
		}
		void* try_allocate_array(std::size_t n) {
			if (list_trait<List>::empty(_list)) { initialize(); }
			if (list_trait<List>::is_exhausted(_list)) return nullptr;
			
			//si la list esta vacia, retornamos un nullptr
			// si no lo esta list.allocate(n*node_size)
			return list_trait<List>::allocate_array(_list,n);;

		}
		bool try_deallocate_array() {
			//si la list esta vacia, retornamos un nullptr
				// si no lo esta list.allocate(n*node_size)
			return false;
		}
		void node_size()const {
			return _node_size;
		}
		void capacity_left()const {
			// obtenemos el numero de nodes que aun no estan tomados
			//  lo que aun queda libre = node_size *  numero de nodos 
		}
		arena_allocator_type& get_resource(){
			// arena es una clase encargada de crea la region de mem
			// usa  un allocator , aqui lo retornamos
			// arena.get_allocator();
		}
	
	private:
		void initialize() {
			
			auto mem = _mem_arena.allocate_block();
			std::size_t num = _block_size / _node_size; 
			list_trait<List>::insert_nodes(_list, mem, _node_size, _block_size); 
		}
		arena_allocator_type _mem_arena;
		List _list;
		std::size_t _node_size; //mem for each node
		std::size_t _block_size; // total memory allocated//region for allocator
	};
	
	template<class List, class Allocator>
	class tiny_allocator_traits<mem_pool<List, Allocator>> {
	public:
		using allocator_type = mem_pool<List, Allocator>;
		using is_block_allocator = std::true_type;
		static void* allocate_node(allocator_type & mempool, std::size_t size)  noexcept {
			return mempool.allocate_node();
		}
		static void deallocate_node(allocator_type& allocate, void* ptr, std::size_t size) {
			allocate.deallocate_node(ptr);
		}
		/**
		* alloca n nodes . el tama�o de cada node es dado en 
		* el constructor
		* 
		*/
		static void* allocate_array(allocator_type& allocate, std::size_t n) {
			return  allocate.allocate_array(n);
		}
		static void deallocate_array(allocator_type& mempool, void* ptr, std::size_t n) { 
			
		}
	};
	 




	

















	
		template<typename T>
		class HeapAllocator {
		public:
			HeapAllocator() {};
			T* allocate(std::size_t numobjs) { 
				return static_cast<T*>(operator new(sizeof(T) * numobjs));;
			}
			void  deallocate(T* p  ) {
				operator delete(p);
			}
	
		};
		template<typename T>
		class tiny_allocator_traits<HeapAllocator<T>>{
		public:
			using allocator_type		 = HeapAllocator<T>;
			using is_block_allocator	 = std::false_type;
			using has_fallback_allocator = std::false_type;


		 
			static void* allocate(allocator_type& allocator, std::size_t size)  noexcept {
				return allocator.allocate(1);
			}
			static void deallocate(allocator_type& allocate, void* ptr, std::size_t size) {
				allocate.deallocate_node(ptr);
			}
			static void* allocate_node(allocator_type& allocator, std::size_t size)  noexcept {
				return allocator.allocate(1);
			}
			static void deallocate_node(allocator_type& allocate, void* ptr, std::size_t size) {
				
					allocate.deallocate(reinterpret_cast<T*>(ptr));
			}
			/**
			* alloca n nodes . el tama�o de cada node es dado en
			* el constructor
			*
			*/
			static void* allocate_array(allocator_type& allocator, std::size_t n) {
				return  allocator.allocate(n);
			}
			static void deallocate_array(allocator_type& allocator, void* ptr, std::size_t n) {
				allocator.deallocate(reinterpret_cast<T*>(ptr));
			}

		private:
		};









		template<typename T>
		class StackAllocator {
		public:
			StackAllocator() {};
			T* allocate(std::size_t numobjs) { 
				return static_cast<T*>(std::malloc(sizeof(T) * numobjs));
			}
			void  deallocate(T* p, std::size_t numobjs) {
				std::free(p);
				
			}
		};

		template<typename T>
		class tiny_allocator_traits<StackAllocator<T>> {
		public:
			using allocator_type = StackAllocator<T>;
			using is_block_allocator = std::false_type;
			using has_fallback_allocator = std::false_type;
			static void* allocate(allocator_type& allocate, std::size_t numobjs)  noexcept {
				return allocate.allocate(numobjs);
			}
			static void deallocate(allocator_type& allocate, void* ptr, std::size_t numobjs)noexcept {
				allocate.deallocate(ptr, numobjs);
			}


			static void* allocate_node(allocator_type& allocator, std::size_t size)  noexcept {
				return allocator.allocate(1);
			}
			static void deallocate_node(allocator_type& allocate, void* ptr, std::size_t size) {

				allocate.deallocate(reinterpret_cast<T*>(ptr),size);
			}


			static void* allocate_array(allocator_type& allocate, std::size_t count) noexcept {
				return allocate.allocate(count);
			}
			static void deallocate_array(allocator_type& allocate, void* ptr, std::size_t count) noexcept {
				allocate.deallocate(reinterpret_cast<T*>(ptr), count);
			}




		private:
		};
		template<typename T = std::byte>
		class StackBlockAllocator {
		public:
			StackBlockAllocator(){}
			StackBlockAllocator(std::size_t block_size): _block_size(block_size){};
			/*
				tengo que hacer dos metodos . 
				el primero : usa el block_size para calcular el block size
			*/
			T* allocate() {
				return static_cast<T*>(std::malloc(sizeof(T) * _block_size));
			}
			T* allocate(std::size_t n) {
				return static_cast<T*>(std::malloc(sizeof(T) * n));
			}
			void  deallocate(void* p, std::size_t ) {
				std::free(p);

			}
			std::size_t _block_size;
		};
		
		
		// https://github.com/BobSteagall/CppCon2017/blob/master/How%20to%20Write%20a%20Custom%20Allocator%20-%20Bob%20Steagall%20-%20CppCon%202017.pdf


		 


		template<   typename ...T>
		class  tiny_allocator; 
		template<typename T, template<typename>class Allocator >
		class  tiny_allocator<T, Allocator<T>> {
		public:
			using value_type = T;
			using pointer = T*;
			using const_pointer = const T;
			using void_pointer = void*;
			using const_void_pointer = const void*;
			using size_type = std::size_t;
			using allocator_type = Allocator<T>;
			template<typename U>
			struct rebind {
				using other = tiny_allocator<U, Allocator<U>> ;
			};
			tiny_allocator(allocator_type allocator = {}) :_alloc(allocator) {};
			~tiny_allocator() = default;
			template<typename U>
			tiny_allocator(const tiny_allocator<U, Allocator<U>>& other) {}
			pointer allocate(size_type numobjs){
				std::printf(" allocate");
				 
				   
				  return static_cast<pointer>(tiny_allocator_traits<Allocator<T>>::allocate(_alloc));
				 
				 
			}
			void  deallocate(pointer p, size_type numobjs) {
				std::printf("deallocate");
				_alloc.deallocate(p, numobjs);
			}
			template<typename U, typename ...Args>
			void  construct(U *ptr, Args&&...args){
				new (ptr)U(std::forward<Args>(args)...);
			}
			template<typename U>
			void destroy(U *ptr){
				ptr->~U();
			}
		private:

			allocator_type _alloc;
		};
	 

	template<class T>
	class TrackingAllocator
	{
	public:
		using value_type = T;

		using pointer = T*;
		using const_pointer = const T*;

		using size_type = size_t;

		TrackingAllocator() = default;

		template<class U>
		TrackingAllocator(const TrackingAllocator<U>& other) {}

		~TrackingAllocator() = default;

		pointer allocate(size_type numObjects)
		{
			mAllocations += numObjects;
			return static_cast<pointer>(operator new(sizeof(T) * numObjects));
		}

		void deallocate(pointer p, size_type numObjects)
		{
			operator delete(p);
		}

		size_type get_allocations() const
		{
			return mAllocations;
		}

	private:
		static size_type mAllocations;
	};
 

	template<class T>
	typename TrackingAllocator<T>::size_type TrackingAllocator<T>::mAllocations = 0;
//https://github.com/foonathan/memory/blob/main/include/foonathan/memory/memory_arena.hpp
//https://github.com/foonathan/memory/blob/main/src/memory_arena.cpp
	 
	class mem_stack {
	public:
		
		struct mem_stack_node {
			mem_stack_node* _prev{ nullptr };
			void* _ptr;

			std::size_t _data{ 0 };
			mem_stack_node() noexcept = default;
			
		};
		 
		// 
		mem_stack(){}
		 
		
		~mem_stack(){}
		// toma la mem, construcye un node con el inicio del bloque
		// que 
		void push(void*mem) {
		
			std::size_t sizeNodeBlock = sizeof(mem_stack_node);
			auto node = ::new(mem) mem_stack_node();
			_num_blocks_allocated++;
			node->_data = _num_blocks_allocated;
			 
			node->_ptr =static_cast<void*>(reinterpret_cast<std::byte*>(mem) + sizeNodeBlock);
			if (!_head) {
				_head = node;
				return;
			}
			
			
			node->_prev =_head;
			
			_head = node;
		

		};
		bool owner(void * ptr) const { 
			std::byte* bptr = static_cast<std::byte*>(ptr);
			auto node = _head;
			while (node)
			{
				bool bisinregion = uintptr_t(bptr) > uintptr_t(node->_ptr) && uintptr_t(bptr) > uintptr_t(bptr + node->_data);
				if (bisinregion) return true;
				node = node->_prev;

			}
			return false;
		}
		mem_stack_node& top() const { return *_head; }
		const mem_stack_node& pop()  {
			if (!_head->_prev) {
				_num_blocks_allocated = 0;
				return *_head;
			}
			mem_stack_node* node = _head;

			_head = _head->_prev;
			_num_blocks_allocated--;
			return *node;
		}

		
		std::size_t _num_blocks_allocated{ 0 };
		std::size_t size()const {
			return _num_blocks_allocated;
		}
		void   deallocate() {
			void* ptr = reinterpret_cast<void*>(_head);
			std::free(ptr);
		}
		
		mem_stack_node* _head{ nullptr };

	};
	class CacheNop{};
	 
	struct fifo_type_policie {};
	struct none_type_policie {};
	template<typename CacheType = none_type_policie, std::size_t NBuckets=1024>
	class CacheAsSimpleAsPosibleImpl {
	public:
		struct CacheLine {
			void* _ptr{ nullptr };
			operator void* ()const {
				return _ptr;
			 }
		};
		bool is_cache_fill()const{
			return _cache.size() >= NBuckets;
		}
		bool  is_empty()const {
			return  _cache.empty();
		}
		std::size_t  size()const {
			return _cache.size();

		}
		void* get_tag_dispatch(fifo_type_policie) {
			auto ptr = _cache[_cache.size() - 1]; 
			_cache.pop_back();
			return ptr;
		}
		//fallback:none_type_policie
		void * get_tag_dispatch(...){
			auto ptr = _cache[_cache.size() - 1];
			_cache.pop_back();
			return ptr;
		}
	 
		void* get( ){
			// encuentra un mem , el primero y lo retorna
			/*auto ptr = _cache[_cache.size() - 1];
			
			_cache.pop_back();*/
			return get_tag_dispatch(CacheType{});
			 
		}
		// return true if the operation has    accomplished your aim
		bool put(void* mem){
			// tiene que buscar si esta repetido.
			// 
			if (is_cache_fill())return false;
			_cache.push_back({mem});
			return true;
		}
	private:
		// size of cache is fixed.
		std::vector<CacheLine> _cache;
		 
	};
	/*
	block area es la region entera que mem arena gestiona. Cuando mem arena esta region el liberada
	block size es el tama�o de cada node que el allocated en la stack
	que ocurre cuando el arena no tiene mas local area ? pues o  bien crear una nueva region y a�adirla a la antigua
	o bien crear un out memorry exception
	TODO: tengo que a�adir un cache? CacheLine{ptr, node_size},  si hay un deallocated node puedo usar ese trozo para obtener esa memroia meterla en el cache
	*/
	template<class Cache, typename  = std::void_t<>>
	struct has_cache : std::false_type {};

	template<class Cache>
	struct has_cache<Cache, std::void_t<decltype(std::declval<Cache>().get() /*&& std::declval<Cache>().put()*/)>> : std::true_type{};

	template<class Cache>
	constexpr static bool has_cache_v = has_cache<Cache>::value;


	template<class Allocator = StackBlockAllocator<std::byte>, class Cache = CacheNop, class AllocatorFallback= HeapAllocator<std::byte>, bool requiredCache=has_cache_v<Cache>&& true>
	class mem_arena;
	template<class Allocator , class Cache ,class AllocatorFallback>
	class mem_arena<Allocator, Cache, AllocatorFallback, true> {
	public:
		using is_cached = std::true_type;
		using cache_type = Cache;
		using allocator_type = Allocator;
		using allocator_fallback_type = AllocatorFallback;
		using node_type = mem_stack::mem_stack_node; 
		constexpr static std::size_t node_size = sizeof(mem_stack::mem_stack_node);
		mem_arena() {}
		 
		mem_arena(std::size_t blockArea, std::size_t block_size) : _allocator(allocator_type(blockArea)), _stack(), _block_size(block_size), _num_max_blocks(blockArea / block_size), _cache(Cache()) {}
		 
		~mem_arena() {
//			_stack.deallocate();
		}

		mem_arena& operator=(mem_arena&& other) {
			mem_arena arena_temp(other);
			std::swap(*this, arena_temp);
			return *this
		}
		// 
		/*
		crete a new block . it uses the allocator  block
		and push the mem in the stack
		*/
		void* allocate_block() {
			return _allocate_block();
		}
		void* _allocate_block(std::true_type) {
			std::cout << "" << "\n";
			return nullptr;
		}
		void* _allocate_block(...) {
			if (_ptr == nullptr) {
				_ptr = reinterpret_cast<std::byte*> (get_allocator().allocate(0));

			}
		 if (!_cache.is_empty()) {
			 return _cache.get();
				} 
			_stack.push(_ptr);
			
			_ptr += _block_size;
			_num_blocks++;
			return _stack.top()._ptr;
		}



		//take the block  top in the stack
		// allocator.allocate_block();
		// stack.push();
		void* current_block() const {

			return _stack.top()._ptr;
		}
		//
		//usa dellocated_block() del top
		// busca el block en el top
		// y deallocated el block usando el get_allocator().deallocated_block();;
		void deallocate_block() {
			auto block = _stack.top();
			_cache.put(block._ptr);
			_num_blocks--;
			/*esta llamada no puede deallocar un node. la arena tiene que deallocaar nodos a la vez haciendo un release
				lo que si puede hacerse es usar un cahce para meter este nodo idle y poder usarlo en el allocate_block*/
				// get_allocator().deallocate(block._ptr, 0);

		}


		/*
		wrapper for stack.owner()
		search in entire space of arena(all blocks in stack)
		and chcks if ptr is  inside of block

		*/
		bool  owner(void* ptr) {
			return _stack.owner(ptr);
		}

		inline auto& get_allocator() const {
			return _allocator;
		}
		inline auto& get_allocator() {
			return _allocator;
		}
		inline auto& get_cache() {
			return _cache;
		}
		inline  auto& get_cache()const  {
			return _cache;
		}
		std::size_t cacheSize{ 1224 };
		allocator_type _allocator;
		mem_stack _stack;
		std::size_t _block_size{ 0 };
		std::byte* _ptr{ nullptr };
		std::size_t _num_max_blocks{ 0 };
		std::size_t _num_blocks{ 0 };
		Cache _cache;
	};
	template<class Allocator, class Cache, class AllocatorFallback>
	class mem_arena<Allocator, Cache,   AllocatorFallback, false> {
	public:
		using allocator_type = Allocator;
		using allocator_fallback_type = AllocatorFallback;
		using node_type = mem_stack::mem_stack_node;
		using is_cached = std::false_type;
		constexpr static std::size_t node_size = sizeof(mem_stack::mem_stack_node);
		mem_arena(){}
		mem_arena(std::size_t blockArea, std::size_t block_size) : _allocator(allocator_type(blockArea)), _stack(), _block_size(block_size), _num_max_blocks(blockArea / block_size), _allocator_fallback(allocator_fallback_type()){}
		~mem_arena() {
			//delete _stack.top()._ptr;
		}
		// arena move constructor
		// cambia la propiedad(borrowing) del 
		mem_arena(mem_arena&& other) {
			_block_size = other._block_size;
			_num_blocks = other._num_blocks;
			_num_max_blocks = other._num_max_blocks;
			_allocator = std::move(other._allocator);
			other._block_size = 0;
			other._num_blocks = 0;
			other._num_max_blocks = 0;
			other._allocator = nullptr;
		}

		mem_arena& operator=(mem_arena&& other) {
			mem_arena arena_temp(other);
			std::swap(*this, arena_temp);
			return *this
		}
		// 
		/*
		crete a new block . it uses the allocator  block
		and push the mem in the stack
		*/
		void* allocate_block() {
			return _allocate_block( );
		}
		void* _allocate_block(std::true_type) {
			std::cout << "" << "\n";
			return nullptr;
		}
		void* _allocate_block(...) {
			if (_ptr == nullptr) {
				_ptr = reinterpret_cast<std::byte*> (get_allocator().allocate(0));
			}
			if(_num_blocks >= _num_max_blocks){
				std::cout << "hacemos algo con la mem en la arena. ha alcanzado su maxima capacidad" << "\n";
			 
				/*TODO aqui debe usar para que puede ser cualquier allocator 
					tiny_allocator_traits<allocator_fallback_type>::allocate(_allocate, num)*/
				return reinterpret_cast<std::byte*> (tiny_allocator_traits<allocator_fallback_type>::allocate(get_allocator_fallback(), _block_size));
			}
			_stack.push(_ptr);
			_ptr += _block_size;
			_num_blocks++;
			return _stack.top()._ptr;
		}



		//take the block  top in the stack
		// allocator.allocate_block();
		// stack.push();
		void* current_block() const { 
			return _stack.top()._ptr;
		}
		//
		//usa dellocated_block() del top
		// busca el block en el top
		// y deallocated el block usando el get_allocator().deallocated_block();;
		 
			/*2. despues tengo que hacer eeste get_allocator_block().deallocate_block() 
				2.1 tengo que a�adir el fallback en la el mem arena 
				3.tengo que probar el owner,*/
		void deallocate_block() {
			auto block = _stack.top();
			
		// 	get_allocator().deallocate(block._ptr,0);
			_num_blocks--;
			/*esta llamada no puede deallocar un node. la arena tiene que deallocaar nodos a la vez haciendo un release
				lo que si puede hacerse es usar un cahce para meter este nodo idle y poder usarlo en el allocate_block*/
				// get_allocator().deallocate(block._ptr, 0);

		}


		/*
		wrapper for stack.owner()
		search in entire space of arena(all blocks in stack)
		and chcks if ptr is  inside of block

		*/
		bool  owner(void* ptr) {
			return _stack.owner(ptr);
		}

		auto& get_allocator() const {
			return _allocator;
		}
		auto& get_allocator() {
			return _allocator;
		}
		auto& get_allocator_fallback() const {
			return _allocator_fallback;
		}
		auto& get_allocator_fallback() {
			return _allocator_fallback;
		}
		allocator_type _allocator;
		allocator_fallback_type  _allocator_fallback;
		mem_stack _stack;
		std::size_t _block_size{ 0 };
		std::byte* _ptr{ nullptr };
		std::size_t _num_max_blocks{ 0 };
		std::size_t _num_blocks{ 0 };

	};

	



	 
	void main_small_list() {
		if (0) {
			//  tengo que hacer el mem_pool
	//		mem_arena<StackBlockAllocator<std::byte>, CacheNop> arenav2;
			
			/*quizas se necesite un trait para mejar el mem_arena  con cache o sin cache?
			mempool.try_allocate_node() usa un fallback para evitar cuando no se usa memoria	*/

		}
		if ( 1 ) { // MEM_STACK
			{

				mem_stack::mem_stack_node stack_node;
				std::size_t blocksize = 512 /*- sizeof(mem_stack<>::mem_stack_node)*/;
				std::size_t nodesize = sizeof(mem_stack::mem_stack_node);
				bool bisAlign = memory::align::is_alignment(blocksize);

				mem_stack _stack;
				void* ptr0 = std::malloc(sizeof(mem_stack::mem_stack_node) + nodesize);
				void* ptr1 = std::malloc(sizeof(mem_stack::mem_stack_node) + nodesize);
				_stack.push(ptr0);
				_stack.push(ptr1);
				const mem_stack::mem_stack_node& n0 = _stack.pop();
				assert(n0._ptr == (static_cast<const std::byte*>(ptr1) + nodesize));
				const mem_stack::mem_stack_node& n1 = _stack.pop();
				assert(n1._ptr == (static_cast<const std::byte*>(ptr0) + nodesize));
				assert(_stack.size() == 0);
			}
			{
				mem_stack::mem_stack_node stack_node;
			}
			

		}
		if (1) {
			// namespace sugar
			using namespace memory::sugar;
			std::size_t s = 1_KiB;
			std::cout << " " << "\n";
		}
		if (1) {
			//  comprobamos el cache
			CacheAsSimpleAsPosibleImpl<none_type_policie> _cache;
			void * ptr = std::malloc(1);
			void* ptr1 = std::malloc(1);
			_cache.put(ptr);
			assert(_cache.size() == 1);
			if (auto i = _cache.get(); i !=nullptr) assert(1);
			else  assert(0);


			assert(_cache.size() == 0);
			_cache.put(ptr1);
			assert(_cache.size() == 1);
			if (!_cache.is_empty()) {
				void *t = _cache.get();
				assert(ptr1==t);
				
			}

			assert(_cache.size()==0);
			std::cout << " " << "\n";
			{
				CacheAsSimpleAsPosibleImpl<none_type_policie> _cachet;
				// max num of put + 1
				for (int i = 0; i < 1025; i++) {
					void* ptr = std::malloc(1);
					 
					_cachet.put(ptr);
					
					
				}
				for (int i = 0; i < 1024; i++) {
					assert(nullptr != _cachet.get());
					 
				}
				assert(_cache.size() == 0);
				std::cout << " " << "\n";

			
			}
			{
			 
				for (auto ii : { 1<<1,1 << 2, 1 << 3, 1 << 5, 1 << 8 }) {
					for (auto sizei : { 1 << 1,1 << 2, 1 << 3, 1 << 5, 1 << 8 }) {
						CacheAsSimpleAsPosibleImpl<none_type_policie> _cache_ii;
						for (int i = 0; i < ii; i++) {
							void* ptr = std::malloc(sizei);
							_cache_ii.put(ptr);
						}
						for (int i = 0; i < ii; i++) {
							assert(nullptr != _cache_ii.get());

						}
					
					}
					
				}
			}
			{
				CacheAsSimpleAsPosibleImpl<none_type_policie> _cachet;
			}
		}
		if (1) { // arena with cached simple
			using namespace memory::sugar;
			if (0) {
				// arena sin cache
				// mem area de la arena debe ser grande.
				// el bloque tb.
				// el allocator que tiene allocate  al principio el sizeTotal , la region.
				// esta es devida en trozos que son asignados a la stack. la stack retorn trozos de tam�o node_size
				// el mem pool usa el mem_arena. el pool debe dar al principio  mem area region al arena.
				// cuando se pida mem al pool este le pedira un blocque a la arena. 
				// lo a�ade a la mem_pool._list que lo gestiona en nodos dandoselo 

				std::size_t sizeTotal = 3_KiB;
				std::size_t node_size = 3_KiB;
				mem_arena<StackBlockAllocator<std::byte>, CacheNop> arena(sizeTotal, node_size);
				void* ptr = arena.allocate_block();
				void* ptr1 = arena.allocate_block();
				void* ptr2 = arena.allocate_block();
				arena.deallocate_block();
				std::cout << " " << "\n";
			}
			if (0) {
				//mem_arena<StackBlockAllocator<std::byte>, CacheNop> arenav2;
				bool bhit = has_cache_v<CacheAsSimpleAsPosibleImpl<none_type_policie>>;

				std::size_t sizeTotal = 1_KiB;
				std::size_t node_size = mem_arena<StackBlockAllocator<std::byte>, CacheAsSimpleAsPosibleImpl<none_type_policie>>::node_size + 32;
				mem_arena<StackBlockAllocator<std::byte>, CacheAsSimpleAsPosibleImpl<none_type_policie>> arena(sizeTotal, node_size);
				void* ptr = arena.allocate_block();
				std::size_t size = arena.get_cache().size();
				assert(size == 0);


				void* ptr1 = arena.allocate_block();
				size = arena.get_cache().size();
				assert(size == 0);


				arena.deallocate_block();
				size = arena.get_cache().size();
				assert(size == 1);


				void* ptr2 = arena.allocate_block();
				size = arena.get_cache().size();
				assert(ptr1 == ptr2);
				assert(size == 0);
				void* ptr_current = arena.current_block();
				assert(ptr2 == ptr_current);
				/*
				void* ptr1 = arena.allocate_block();
				void* ptr_current2 = arena.current_block();
				*/
				// arena.deallocate_block();


			/*	void* ptr = tiny_allocator_traits<mem_pool<small_list_simpl<std::byte>, HeapAllocator<std::byte>>>::allocate_node(mempool);
				tiny_allocator_traits<mem_pool<small_list_simpl<std::byte>, HeapAllocator<std::byte>>>::deallocate_node(ptr);*/
			}
			
			std::cout << " " << "\n";

		}
		if (1) { // mem_pool
			if(0){
				using namespace memory::sugar;
				std::size_t sizeBlock =  1_KiB;
				std::size_t numBlocks = 2;
				mem_pool < small_list_simpl<std::byte>, mem_arena<StackBlockAllocator<std::byte>, CacheNop>> mpool(512, (512) / 2);
			
				// void* ptr = mpool.allocate_node();
			/*	try allocate debe usar el  is_exhausted del list esto no funciona  los contadores...
					mira el dibujo para ver como funciona*/
				void* ptrmp = mpool.try_allocate_node();
				assert(ptrmp != nullptr);
				void* ptrmp1 = mpool.try_allocate_node();
				assert(ptrmp1 != nullptr);
				void* ptrmp2 = mpool.try_allocate_node();
				assert(ptrmp2 == nullptr);
			}
			if (1) {
				using namespace memory::sugar;
				if(0){
					std::size_t sizeBlock = 1_KiB;
					std::size_t numBlocks = 2;
					using mem_pool_arena = mem_pool < small_list_simpl<std::byte>, mem_arena<StackBlockAllocator<std::byte>, CacheNop>>;
					  mem_pool_arena   mpool(512, (512) / 2);
					void* ptrmp = mpool.allocate_node();
					assert(ptrmp != nullptr);
					void* ptrmp1 = mpool.allocate_node();
					assert(ptrmp1 != nullptr);
					void* ptrmp2 = mpool.allocate_node();
					assert(ptrmp2 == nullptr);
				}
				// using tiny_allocator_traits<mem_pool_arena>
				if (0) {
					std::size_t sizeBlock = 1_KiB;
					std::size_t numBlocks = 2;
					using mem_pool_arena = mem_pool < small_list_simpl<std::byte>, mem_arena<StackBlockAllocator<std::byte>, CacheNop>>;
					 mem_pool_arena  mpool(512, (512) / 2);
					 void* ptrmp =  tiny_allocator_traits<mem_pool_arena>::allocate_node(mpool,0); 
					 assert(ptrmp != nullptr);
					 void* ptrmp1 = tiny_allocator_traits<mem_pool_arena>::allocate_node(mpool, 0);
					 assert(ptrmp1 != nullptr);
					 void* ptrmp2 = tiny_allocator_traits<mem_pool_arena>::allocate_node(mpool, 0);
					 
					
					 assert(ptrmp2 == nullptr);
					 
				}
				if (1) {
					std::size_t sizeTotalBlock = 1_KiB;
					std::size_t numBlocks = 2;
					using mem_pool_arena = mem_pool < small_list_simpl<std::byte>, mem_arena<StackBlockAllocator<std::byte>, CacheNop>>;
					mem_pool_arena  mpool(sizeTotalBlock , numBlocks);
					void * ptr =  tiny_allocator_traits<mem_pool_arena>::allocate_array(mpool, 1);
					tiny_allocator_traits<mem_pool_arena>::deallocate_array(mpool, ptr, 1);
				
					void* ptr1 = tiny_allocator_traits<mem_pool_arena>::allocate_array(mpool, 1);
					assert(ptr != nullptr);
					assert(ptr1 != nullptr);
					std::cout << " " << "\n";
				}
				

				
			}
			if(1){
				using namespace memory::sugar;
				std::size_t sizeBlock = 512;
				std::size_t numBlocks = 2;
				mem_pool < small_list_simpl<std::byte>, mem_arena<StackBlockAllocator<std::byte>, CacheNop>> mpool(1_KiB, (1_KiB) / 4);
				mpool.try_allocate_array(1);
				std::cout << " " << "\n";

			}

			/*	mem_pool < small_list_simpl<std::byte>, HeapAllocator<std::byte>> mempool((1024) / 2, 1024);
				mem_pool < small_list_simpl<std::byte>, StackAllocator<std::byte>> mempool((1024) / 2, 1024);
				mem_pool < small_list_simpl<std::byte>, HeapAllocator<std::byte>> mempool((1024) / 2, 1024);
				mem_pool < small_list_simpl<std::byte>, StackBlockAllocator<std::byte>> mempool((1024) / 2, 1024);
				mem_pool < small_list_simpl<std::byte>, mem_arena<StackBlockAllocator<std::byte>, CacheNop>> ;
				mem_pool < small_list_simpl<std::byte>, mem_arena<StackBlockAllocator<std::byte>, CacheAsSimpleAsPosibleImpl<none_type_policie>>> mempool_with_arena;*/
		}
		if(1){ // TEST_LIST_TRAIT
			if (0) {


				HeapAllocator<float> allocator;



				// block size : area total
				std::size_t _block_size = 4 * sizeof(float) * list_trait<small_list_simpl<std::byte>>::size_of_nodelist;
				std::size_t _node_size = sizeof(float) + list_trait<small_list_simpl<std::byte>>::size_of_nodelist;
				std::size_t num = _block_size / _node_size;
				small_list_simpl<std::byte> sm_list;
				std::byte* mem = reinterpret_cast<std::byte*>(allocator.allocate(_block_size));

				list_trait<small_list_simpl<std::byte>>::insert_nodes(sm_list, mem, _node_size, _block_size);
				void* node0 = list_trait<small_list_simpl<std::byte>>::allocate_node(sm_list);
				void* node1 = list_trait<small_list_simpl<std::byte>>::allocate_node(sm_list);
				void* node2 = list_trait<small_list_simpl<std::byte>>::allocate_node(sm_list);
				void* node3 = list_trait<small_list_simpl<std::byte>>::allocate_node(sm_list);

				std::size_t rest0 = list_trait<small_list_simpl<std::byte>>::get_num_nodes(sm_list);
				assert(rest0 == 13);
				list_trait<small_list_simpl<std::byte>>::deallocate_node(sm_list, node0);
				std::size_t rest2 = list_trait<small_list_simpl<std::byte>>::get_num_nodes(sm_list);
				list_trait<small_list_simpl<std::byte>>::deallocate_node(sm_list, node1);
				std::size_t rest3 = list_trait<small_list_simpl<std::byte>>::get_num_nodes(sm_list);
				auto map_node = [](auto&& node) {

					std::cout << " " << node._data << "\n";
				};
				list_trait<small_list_simpl<std::byte>>::map(std::move(sm_list), std::move(map_node));

				auto ff = [&](auto& node)->bool {
					if (node._ptr == node0) {
						return true;
					};
					return false;
				};
				list_trait<small_list_simpl<std::byte>>::find_if(std::move(sm_list), std::move(ff));
				std::cout << " " << "\n";
			}
			if(0){ // small list tests allocate_array

				HeapAllocator<float> allocator;
				std::size_t _block_size = (  sizeof(float)+list_trait<small_list_simpl<std::byte>>::size_of_nodelist)*16 ;
				std::size_t _node_size = sizeof(float) + list_trait<small_list_simpl<std::byte>>::size_of_nodelist;
				std::size_t num = _block_size / _node_size;
				small_list_simpl<std::byte> sm_list;
				std::byte* mem = reinterpret_cast<std::byte*>(allocator.allocate(_block_size));

				list_trait<small_list_simpl<std::byte>>::insert_nodes(sm_list, mem, _node_size, _block_size);
				std::size_t si =  list_trait<small_list_simpl<std::byte>>::get_num_nodes(sm_list);
				assert(num == si);
				std::size_t sizeBytes = 0;
				auto map_node = [&](auto&& node) { 
					
					if (node._ptr) {
						std::cout << " "<< node._ptr<<" " << node._data << " bytes: "<<  sizeBytes <<"\n";
					}
					else
					{
						std::cout << "blk extension		" << node._ptr << " " << node._data << " bytes: " << sizeBytes << "\n";
							
					}
					sizeBytes += _node_size;
				};
			//	list_trait<small_list_simpl<std::byte>>::map(std::move(sm_list), std::move(map_node));
				list_trait<small_list_simpl<std::byte>>::allocate_array(sm_list, 2);
				
				list_trait<small_list_simpl<std::byte>>::map(std::move(sm_list), std::move(map_node));
				bool bit1 = list_trait<small_list_simpl<std::byte>>::is_exhausted(sm_list);
				 list_trait<small_list_simpl<std::byte>>::allocate_array(sm_list, 2);
				 bool bit = list_trait<small_list_simpl<std::byte>>::is_exhausted(sm_list);
				 
				std::cout << " " << "\n";

				// std::cout << " current node " << list_trait<small_list_simpl<std::byte>>::current_node(sm_list)->_data << "\n";
				/*list_trait<small_list_simpl<std::byte>>::allocate_array(sm_list, 2);
				std::cout << " current node " << list_trait<small_list_simpl<std::byte>>::current_node(sm_list)->_data << "\n";
				list_trait<small_list_simpl<std::byte>>::map(std::move(sm_list), std::move(map_node));*/
				// uso list_trait<small_list_simpl<std::byte>>::is_exhausted(sm_list);
				// con un while para darle toda la capacidad a la lista. despues tengo que 

				 
				
			}
			if(1){ // list_trait<small_list_simpl<std::byte>>::allocate_array
				HeapAllocator<float> allocator;

				std::size_t _block_size = (sizeof(float) + list_trait<small_list_simpl<std::byte>>::size_of_nodelist) * 16;
				std::size_t _node_size = sizeof(float) + list_trait<small_list_simpl<std::byte>>::size_of_nodelist;
				std::size_t num = _block_size / _node_size;
				small_list_simpl<std::byte> sm_list;
				std::byte* mem = reinterpret_cast<std::byte*>(allocator.allocate(_block_size));
				std::size_t sizeBytes = 0;
				list_trait<small_list_simpl<std::byte>>::insert_nodes(sm_list, mem, _node_size, _block_size);
				auto map_node = [&](auto&& node) {

					if (node._ptr) {
						std::cout << " " << node._ptr << " " << node._data << " bytes: " << sizeBytes << "\n";
					}
					else
					{
						std::cout << "blk extension		" << node._ptr << " " << node._data << " bytes: " << sizeBytes << "\n";

					}
					sizeBytes += _node_size;
				};
				
				while (!list_trait<small_list_simpl<std::byte>>::is_exhausted(sm_list))
				{
					std::size_t s = list_trait<small_list_simpl<std::byte>>::capacity_rest(sm_list);
					std::cout << s << "\n";
					list_trait<small_list_simpl<std::byte>>::allocate_array(sm_list, 4);
					 
				};
				list_trait<small_list_simpl<std::byte>>::map(std::move(sm_list), std::move(map_node));
			//	toca el mem_pool!
			}
			 
		}
		 
		std::cout << " " << "\n";

		auto TEST_ITERATOR = []() {
			if (0) {
		DataStorage1024 data;
			small_list_simpl<std::byte> l(data);
			
			small_list_simpl<std::byte>::iterator_small_list iter_start(l._head);
			small_list_simpl<std::byte>::iterator_small_list iter_end(l._end);
			
			bool isThesame_ptr_1 = iter_start == iter_end;
			;
		 
			small_list_simpl<std::byte>::block_header&  h = (*iter_start);
			small_list_simpl<std::byte>::block_header& hn = *iter_start++;
			small_list_simpl<std::byte>::block_header& hnn = *iter_start;
			iter_start++;
			small_list_simpl<std::byte>::block_header& hnnn = *iter_start;
			++iter_start;
			small_list_simpl<std::byte>::block_header& hnnnn = *iter_start;


			small_list_simpl<std::byte>::iterator_small_list iter_other_i(l._head);
			small_list_simpl<std::byte>::iterator_small_list iter_other_j(l._head);
			bool isThesame_ptr = iter_other_i == iter_other_j;
			iter_other_j++;
			bool isnotThesame_ptr = iter_other_i == iter_other_j;


			}
			if (0) {
				// test traits : 
				bool testtraitsisnotThesame_ptr = std::is_same_v<small_list_simpl<std::byte>::block_header*, std::iterator_traits<small_list_simpl<std::byte>::iterator_small_list>::pointer>;
				bool testtraitsisnotThesame_ref = std::is_same_v<small_list_simpl<std::byte>::block_header&, std::iterator_traits<small_list_simpl<std::byte>::iterator_small_list>::reference>;
				std::cout << " " << "\n";
				;

			}

			{
				// use cbegin, cend, begin, end, for iterator
				/*DataStorage1024 data;
				small_list_simpl<std::byte> l(data);
				
				auto tu = make_iterator_small_list(l);
				small_list_simpl<std::byte>::iterator_small_list start_it = std::get<0>(tu);
				small_list_simpl<std::byte>::iterator_small_list end_it = std::get<1>(tu);
				std::cout << " " << "\n";*/
			}
			if(0){
				/*DataStorage1024 data;
				small_list_simpl<std::byte> l(data);
				auto tu = make_iterator_small_list(l);
				size_t si = 11;
				auto ret_optional =  l.find_if(std::get<0>(tu), std::get<1>(tu), [&](const small_list_simpl<std::byte>::block_header&head) ->bool {
					return  head._data==si ? true : false;
				});
				if (ret_optional.has_value()) {
					auto header_ptr =  ret_optional.value();
					(*header_ptr)._ptr;
					assert((*header_ptr)._data == si);
				}
				
				std::cout << " " << "\n";*/
			}
			if (0) {
				/*DataStorage1024 data;
				small_list_simpl<std::byte> l(data);
				auto tu = make_iterator_small_list(l);
				auto f = [&](const small_list_simpl<std::byte>::block_header& head) ->bool {
					return  head._data == 10 ? true : false;
				};
				auto option = list_trait<small_list_simpl<std::byte>>::find_if(std::move(l), std::move(f));
				std::cout << " " << "\n";*/

			}

			if(0){
				DataStorage1024 data;
				small_list_simpl<std::byte> l(data);
				auto f = [&](const small_list_simpl<std::byte>::block_header& head) ->bool {
					return  head._data == 10 ? true : false;
				};
				auto option = list_trait<small_list_simpl<std::byte>>::find_if(std::move(l), std::move(f));
				std::cout << " " << "\n";
				// tengo que hacer el otro trato para el find_if() para xor_list para esto tengo que hacer los iteratorrs
			}

			if(0){
				DataStorage1024 data;
				xor_list<std::byte> l(data);
				list_trait<xor_list<std::byte>>::return_type;
				// list_trait<xor_list<std::byte>>::current_node();
				list_trait<xor_list<std::byte>>::return_type n =  list_trait<xor_list<std::byte>>::prev_node(l);
				
				xor_list<std::byte>::iterator_xor_list iter(l._head);
				xor_list<std::byte>::iterator_xor_list iter_tail(l._end);
				auto iters = make_iterator_xor_list(std::move(l));
				std::get<0>(iters); std::get<1>(iters);
				
				/*bool b0 =  iter == iter_tail;
				bool b1 = iter_tail == iter_tail;
				bool b2 = iter == iter;*/
				/*xor_list<std::byte>::xor_node const n = *iter++;
				xor_list<std::byte>::xor_node const n0 = *iter++;
				xor_list<std::byte>::xor_node const n1 = *iter++;
				xor_list<std::byte>::xor_node const n2 = *iter++;
				xor_list<std::byte>::xor_node const n3 = *iter++;*/
				/**/
				while (iter!=iter_tail)
				{
					xor_list<std::byte>::xor_node  n0 = *iter;
					std::cout<< n0._size << "\n";
					iter++;
					/*tengo que saber cual es el tail de los cojones
						se debe entrontar en el ultimo node del los bloques*/
					 
				}
				

				std::cout << " " << "\n";
				/*list_trait<xor_list<std::byte>>::begin(l);
				list_trait<xor_list<std::byte>>::end(l);
				list_trait<xor_list<std::byte>>::find_if();
				list_trait<xor_list<std::byte>>::current_node();
				list_trait<xor_list<std::byte>>::prev_node();
				list_trait<xor_list<std::byte>>::next_node();*/
				
				
				
				/*auto f = [&](const small_list_simpl<std::byte>::block_header& head) ->bool {
					return  head._data == 10 ? true : false;
				};
				auto option = list_trait<small_list_simpl<std::byte>>::find_if(std::move(l), std::move(f));
				std::cout << " " << "\n";*/
				// tengo que hacer el otro trato para el find_if() para xor_list para esto tengo que hacer los iteratorrs
			}
			if(0){
				
				DataStorage1024 data;
				std::memset(data.mm,1, DataStorage1024::size_total);
				xor_list<std::byte> lt(data);
				auto f = [](auto block ) ->bool {
					std::cout << block._size << "\n";
					return false;
				};
				//auto iters = make_iterator_xor_list(std::move(l));
				auto iters1 = make_iterator(std::move(lt));
				xor_list<std::byte>::iterator_xor_list itstartlt = std::get<0>(iters1); 
				xor_list<std::byte>::iterator_xor_list itendlt   = std::get<1>(iters1);
				auto op = list_trait<xor_list<std::byte>>::find_if(std::move(lt), std::move(f));
				if (op.has_value()) {
					auto block = *op;
					std::cout << " " << "\n";
				}
				
			}
			 
		// https://en.cppreference.com/w/cpp/utility/optional
		};




		// test find_if  for xoir list list traits and utility methods based on iterator sstuff
		if (0) {

			// 1024 bytes , 32 blockes
			// num de elements =1024*2
			// block_size = 1024
			// num_blocks = 2;
			using DataStorage32_1024 = DataStorage<std::byte, 1024 * 2, 1024>;
			DataStorage32_1024 data;
			std::memset(data.mm, 1, DataStorage32_1024::size_total);
			xor_list<std::byte> lt(data);
			std::byte* b = reinterpret_cast<std::byte*>(lt._head);

			auto iter = std::get<0>(make_iterator(std::move(lt)));
			auto node_next = list_trait<xor_list<std::byte>>::next_node(iter);
			auto node_next1 = list_trait<xor_list<std::byte>>::next_node(iter);
			auto node = list_trait<xor_list<std::byte>>::current_node(lt);
			
			
		}

		// test find_if  for xoir list  ad memset the block 
		if (0) {
			using DataStorage32_1024 = DataStorage<std::byte, 1024 * 2, 1024>;
			DataStorage32_1024 data;
			std::memset(data.mm, 1, DataStorage32_1024::size_total);
			xor_list<std::byte> lt(data);
			auto search_node = [](auto xnode) {
				if (xnode._size > 0) {
					return true;
				}
				return false;

			};


			auto option = list_trait<xor_list<std::byte>>::find_if(std::move(lt), std::move(search_node));
			if (option.has_value()) {
				auto iter = *option;
				auto& blck = *iter;

				int* iptr = reinterpret_cast<int*>(blck._ptr);
				std::memset(blck._ptr, 2, blck._blocksize);
				// std::memset(data.mm, 2, DataStorage32_1024::size_total);
				*iptr = 3256;
				std::cout << " " << "\n";
			}
		}

		// test range iterator for nodes for xoir list 
		if (0) {
			using DataStorage32_1024 = DataStorage<std::byte, 1024 * 4, 1024>;
			DataStorage32_1024 data;
			std::memset(data.mm, 1, DataStorage32_1024::size_total);
			xor_list<std::byte> lt(data);
			xor_list<std::byte>::range_xorlist range(lt._head, lt._end);
			for (auto& n : range) {

				std::cout << " " << n._size << "\n";
			}

		}
		// range iterator
		if (0) {
			using DataStorage32_1024 = DataStorage<std::byte, 1024 * 4, 1024>;
			DataStorage32_1024 data;
			std::memset(data.mm, 1, DataStorage32_1024::size_total);
			small_list_simpl<std::byte> small_list(data);
			small_list_simpl<std::byte>::range_small_list range(small_list._head, small_list._end);
			for (auto& node : range) {
				std::cout << " " << node._data << "\n";

			}
			std::cout << " " <<  "\n";

		}
		// map iterator list_stait map
		if (0) {
			using DataStorage32_1024 = DataStorage<std::byte, 1024 * 4, 1024>;
			DataStorage32_1024 data;
			std::memset(data.mm, 1, DataStorage32_1024::size_total);
			small_list_simpl<std::byte> small_list(data);
			auto f = [](auto & node) {
				std::cout << " " << node._data << "\n";
			};
			list_trait<small_list_simpl<std::byte>>::map(std::move(small_list), std::move(f));
			
			std::cout << " " << "\n";
		}
		if (0) {
			using DataStorage32_1024 = DataStorage<std::byte, 1024 * 4, 1024>;
			DataStorage32_1024 data;
			std::memset(data.mm, 0, DataStorage32_1024::size_total);
			xor_list<std::byte> lisn_ornode(data);
			xor_list<std::byte>::xor_node n;
			
			auto f = [](auto& node) {
				node._blocksize;
				std::memset(node._ptr, 12, node._blocksize);
				std::cout << " " << "\n";
			};
			 
			list_trait< xor_list<std::byte> >::map(std::move(lisn_ornode), std::move(f));
			auto scanFun = [](xor_list<std::byte>::xor_node& node) {
				bool ret = reinterpret_cast<char*>(node._ptr)[0] == 12;
				std::cout << " " << "\n";
			};
			list_trait< xor_list<std::byte> >::map(std::move(lisn_ornode), std::move(scanFun));
			
		}

		if (1) {
		/*	HeapAllocator<int>pool;
			std::vector<int, tiny_allocator<int, HeapAllocator<int>> > v(pool);
			v.push_back(1);
			*/
			
			mem_pool < small_list_simpl<std::byte>, mem_arena<StackBlockAllocator<std::byte>, CacheNop>> mempool((1024) /2, 1024 );
			void * ptr = 
			tiny_allocator_traits<mem_pool < small_list_simpl<std::byte>, mem_arena<StackBlockAllocator<std::byte>, CacheNop>>>::allocate_node(mempool, 0);
			tiny_allocator_traits<mem_pool < small_list_simpl<std::byte>, mem_arena<StackBlockAllocator<std::byte>, CacheNop>>>::deallocate_node(mempool, ptr, 0);
			/*tiny_allocator_traits< HeapAllocator<int>>;*/
			/*HeapAllocator<int>pool;
			memory::DataStorage<int, 1024 * 4, 1024> data{};
			OtroConStaticMemAllocator1<int > pool1(data);
			std::vector<int, tiny_allocator<int, OtroConStaticMemAllocator1<int >> > vv(pool1);
			vv.push_back(1); 
			vv.push_back(2);
			vv.push_back(3);*/
			/*std::vector<int, tiny_allocator<int, HeapAllocator<int>> > v(pool);*/
			// ;
			/*v.push_back(1);;
			v.push_back(2);
			v.push_back(3);*/
			
			

			 /*using DataStorage32_1024 = DataStorage<int, 1024 * 4, 1024>;
			 memory::DataStorage<int, 1024 * 4, 1024> data{};
			 using OtroAllo = OtroConStaticMemAllocator1<int>;
			 std::vector<int, tiny_allocator<int, OtroAllo> > v1;*/
			;
			 /*
			 OtroConStaticMemAllocator<int>vd( data);
			 OtroConStaticMemAllocator1<memory::DataStorage<int, 1024 * 4, 1024>> mm();
			 using OtroAllo = OtroConStaticMemAllocator1<memory::DataStorage<int, 1024 * 4, 1024>>;
			 tiny_allocator1<int, HeapAllocator<int>>;
			 tiny_allocator1<int, OtroConStaticMemAllocator1<memory::DataStorage<int, 1024 * 4, 1024>>>;*/
			 
			/* std::vector<int, tiny_allocator<int, OtroConStaticMemAllocator1<memory::DataStorage<int, 1024 * 4, 1024>>>  > vv;
			 v.push_back(1);;
			 v.push_back(2);
			 v.push_back(3);
			 vv.push_back(1);;
			 vv.push_back(2);
			 vv.push_back(3);*/
			std::cout << " " << "\n";
		}


		TEST_ITERATOR();
		auto TEST_CTR_smalllist = []() {
			DataStorage1024 data;
			//small_list list();
			
			using small_list_simpl_byte = small_list_simpl<std::byte>;
			small_list_simpl_byte  l(data);
			small_list_simpl_byte::mem_block  m = l.get_block(0);
			
			l.owner(m._ptr);
			
			
			
			
		};
		TEST_CTR_smalllist();
		if(0){
			std::allocator<int> alloc;
			/*int * ptr =  alloc.allocate(1024);
			small_list l{ ptr,1024,1024 / 4};*/
			/*xor_list<int> list;
			xor_list<int>::xor_node* head = nullptr;
			list.push(1);
			list.push(2);
			list.push(3);
			list.push(4);
			list.search();
			xor_list<int>::iterator_xor_list iter(list._head);
			int t = *iter++;
			int t1 = *iter++;
			auto iter_tra = list_trait<xor_list<int>>::begin(list);
			iter_tra++;*/

			// detail::list_trait<xor_list<int>>::const_pointer;
			// for(const auto & iter : iter){}
			/*hay que terminar el iterator:
			y hayq  que hacer

			/*tengo que hacer for_each_impl*/

			/*que esta en file :///G:/emule/Compiler%20Explorer%20C++%20Editor%20%231%20Code(24).cpp
			la cosa es encontrar la manera de encontrar un modo para el intervalo de mem.
		tb puedo implementar un un list linked list normal para probar cosas.*/
		/*for (auto const& t : list) {

		}*/
		


			auto TEST_Owner_smallist= []() {
				
				
				
			
				
				
				std::cout << " " << "\n";
			};
			 //TEST_Owner_smallist();
			auto mi_test_para_owner = []() {
				DataStorage1024 data;
				std::byte* ptr = data();
				std::byte* ptr_current = data()+25;
				//std::memset(ptr, 0, DataStorage1024::size_total);
				//https://devblogs.microsoft.com/oldnewthing/20170927-00/?p=97095
				 bool isinarea = (uintptr_t)ptr >= (uintptr_t)ptr_current && (uintptr_t)ptr < (uintptr_t)(ptr + DataStorage1024::size_total);
				return;
			};
			//mi_test_para_owner();
			
			{
			/*	DataStorage1024 data;
				small_list smlist(data);*/
			}
			return;
			{

				DataStorage1024 data;
				std::byte* ptr = data();
				std::byte* ptr_current = ptr + 1023;
				//std::memset(ptr, 0, DataStorage1024::size_total);
				//https://devblogs.microsoft.com/oldnewthing/20170927-00/?p=97095
				DataStorage1024::num_blocks;
				DataStorage1024::size_total;
				DataStorage1024::size_type;

				
				bool isinarea = (uintptr_t)ptr_current >= (uintptr_t)ptr && (uintptr_t)ptr_current < (uintptr_t)ptr + (uintptr_t)DataStorage1024::size_total;;
			
			}
			return;
			
		}
		
	}

	
};
