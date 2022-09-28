
#include <cstdint>
#include <vector>
#include <memory>
#include <iostream>
namespace memory {
	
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
	
	
	struct small_list{
		struct block_header {
			block_header* _next;
			void*	  _ptr;
			size_t _size;
			size_t  _data;
			/*block_header(block_header&& other) noexcept = default;
			block_header& operator=(block_header&& other) noexcept = default;*/
		};
		std::vector<block_header > _list_blocks;
		
		
		/*
		auto mi_test_para_datastorage = []() {
				DataStorage1024 data;
				// DataStorage1024::num_blocks
				DataStorage1024::block_size; //  end_ptr = sizeofhead - block_size 

				char* ptr = data();
				small_list::block_header* ptrheader = reinterpret_cast<small_list::block_header*>(ptr);
				ptrheader->_size = 1;
				ptrheader->_ptr = nullptr;

				ptr += sizeof(small_list::block_header);
				small_list::block_header* ptrheader0 = reinterpret_cast<small_list::block_header*>(ptr);
				ptrheader->_next = ptrheader0;
				ptrheader0->_size = 111;

				ptrheader0->_ptr = nullptr;
				std::cout << "->" << "\n";
				ptr += sizeof(small_list::block_header);
				small_list::block_header* ptrheader1 = reinterpret_cast<small_list::block_header*>(ptr);
				ptrheader0->_next = ptrheader1;
				ptrheader1->_size = 0;
				ptrheader1->_next = nullptr;
				ptrheader1->_ptr = nullptr;


				std::cout << " " << "\n";
				small_list::block_header* ptrcurrent = ptrheader;
				while (ptrcurrent->_next != nullptr)
				{
					ptrcurrent = ptrcurrent->_next;

				}
			};
		*/
		template<size_t N, size_t B>
		explicit small_list(DataStorage<std::byte, N, B>&data) noexcept {
			_block_size = DataStorage<std::byte, N, B>::block_size ;
			std::byte* ptr = data();
			for (auto i = 0; i < DataStorage<std::byte, N, B>::num_blocks; i++) {
				_insert(ptr);
				ptr += _block_size;

			}
			
			
		}
		size_t _block_size;
		// para el interface trait
		bool owner(std::byte * ptr )const{
			owner_imple()
		}
		// para el inteface/trait
		void find_if() {
			find_if_impl()
		}


		// mañana termino la lista tengo que hacer los test los hago aqui pero tengo que hacerlo en de verdad
		void _insert(std::byte* ptr){
			small_list::block_header* ptr_node = reinterpret_cast<small_list::block_header*>(ptr);
			std::size_t sizeheader = sizeof(small_list::block_header);
			std::byte* ptr_start = ptr + sizeheader;
			ptr_node->_data = 1;
			ptr_node->_ptr = ptr_start;
			ptr_node->_size = _block_size;
			if (_ptr_head == nullptr) {
				_ptr_head = ptr_node;
				return;
			}
			ptr_node->_next = _ptr_head;
			_ptr_head = ptr_node;
		}
		small_list(small_list&& other)	{}
		block_header* _ptr_head{ nullptr };
	};
	template<typename T>
	class xor_list{
	private:
	public:
		struct xor_node {
			xor_node* link{ nullptr };
			T t;
		};
		struct iterator_xor_list {
		public:
			using iterator_category = std::bidirectional_iterator_tag;
			using difference_type = std::ptrdiff_t;
			using value_type = T;
			using pointer = T*;  // or also value_type*
			using reference = T&;  // or also value_type&
			iterator_xor_list(xor_node *ptr):_ptr(ptr) {}
			reference operator*() const { return  (_ptr->t); }
			pointer operator->() { return _ptr->t; }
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
				xor_node* next;
				
				_ptr = next;
			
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

		};

		using use_iterator = std::true_type;
		using iterator_type = iterator_xor_list;


		xor_list(){}


		static xor_node* xor_op(xor_node*a, xor_node*b){
			
			return (xor_node*)((uintptr_t)(a) ^ (uintptr_t)(b));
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
				std::cout << current->t << "\n";
				next = xor_op(prev, current->link );
				prev = current;
				current = next;
			}
		}
		xor_node* get_head()const { return _head; }
		xor_node* get_tail()const { return _tail; }
		xor_node* _head = nullptr;
		xor_node* _tail= nullptr;
	private:
		
		
	};


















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

		template< class L >
		struct is_xor_list {
			constexpr static bool value = false;
		};
		template<template<typename> class L, typename T >
		struct is_xor_list<L<T>> {
			constexpr static bool value = std::is_same_v<L<T>, xor_list<T>>;;
		};
		


		//detail::list<xor_list<T>>::begin()
		auto  static begin(const List<T>& l) {
			return detail::iterator_begin(l);
		}
		auto  static end(const List<T>& l) {
			return detail::iterator_end(l);
		}
	};
	void main_small_list() {
		{
			/*Node* head = nullptr;
			push(head, 0);
			push(head, 1);
			traverse(head);*/
		}
		{
			std::allocator<int> alloc;
			/*int * ptr =  alloc.allocate(1024);
			small_list l{ ptr,1024,1024 / 4};*/
			xor_list<int> list;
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
			iter_tra++;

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
			std::cout << t1 << "\n";
			auto mi_test_para_datastorage = []() {
				DataStorage1024 data;
				// DataStorage1024::num_blocks
				DataStorage1024::block_size; //  end_ptr = sizeofhead - block_size 
				
				std::byte* ptr = data();
				small_list::block_header* ptrheader = reinterpret_cast<small_list::block_header*>(ptr);
				ptrheader->_size = 1;
				ptrheader->_ptr = nullptr;

				ptr += sizeof(small_list::block_header);
				small_list::block_header* ptrheader0 = reinterpret_cast<small_list::block_header*>(ptr);
				ptrheader->_next = ptrheader0;
				ptrheader0->_size = 111;

				ptrheader0->_ptr = nullptr;
				std::cout << "->" << "\n";
				ptr += sizeof(small_list::block_header);
				small_list::block_header* ptrheader1 = reinterpret_cast<small_list::block_header*>(ptr);
				ptrheader0->_next = ptrheader1;
				ptrheader1->_size = 0;
				ptrheader1->_next = nullptr;
				ptrheader1->_ptr = nullptr;


				std::cout << " " << "\n";
				small_list::block_header* ptrcurrent = ptrheader;
				while (ptrcurrent->_next != nullptr)
				{
					ptrcurrent = ptrcurrent->_next;

				}
			};
			auto mi_test_para_owner = []() {
				DataStorage1024 data;
				std::byte* ptr = data();
				std::byte* ptr_current = data()+25;
				//std::memset(ptr, 0, DataStorage1024::size_total);
				//https://devblogs.microsoft.com/oldnewthing/20170927-00/?p=97095
				 bool isinarea = (uintptr_t)ptr >= (uintptr_t)ptr_current && (uintptr_t)ptr < (uintptr_t)(ptr + DataStorage1024::size_total);
				return;
			};
			mi_test_para_owner();
			/*small_list::block_header{
				._data=size_t(0),
				._next= nullptr,
				._ptr = nullptr,
				._size = 0
			};*/
			{
				DataStorage1024 data;
				small_list smlist(data);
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

				/*uintptr_t curr_ptr = (uintptr_t)ptr_current;
				uintptr_t max_ptr = (uintptr_t)ptr + (uintptr_t)DataStorage1024::size_total;*/
				//bool tc = curr_ptr < max_ptr;
				bool isinarea = (uintptr_t)ptr_current >= (uintptr_t)ptr && (uintptr_t)ptr_current < (uintptr_t)ptr + (uintptr_t)DataStorage1024::size_total;;
				//if ((uintptr_t)p >= (uintptr_t)regionStart && (uintptr_t)p < (uintptr_t)regionStart + (uintptr_t)regionSize)
			}
			return;
			
		}
		
	}

	
};
