/*
    SkeltonEx11.cc
        Skelton of C++ source code for Ex-11, Prog C++
        Author: Ryoya Torikai
        Date: 2024-11-18
*/

#include <memory>
#include <algorithm>
#include <iostream>

template<class T>
class Vec{
public:
    typedef T* iterator;
    typedef const T* const_iterator;
    typedef size_t size_type;
    typedef T value_type;
    typedef T& reference;
    typedef const T& const_reference;
    Vec() { create(); };
    explicit Vec(size_type n, const T& val = T()) { create(n, val); };
    Vec(const Vec& v) { create( v.begin(), v.end() ); };
    Vec<T>& operator=(const Vec& rhs);
    ~Vec() { uncreate(); };
    T& operator[](size_type i) { return data[i]; };
    const T& operator[](size_type i) const { return data[i]; };
    void push_back( const T& val ) {
        if( avail == limit ){
            grow();
        }
        unchecked_append( val );
    }
    void clear() { uncreate(); }
    size_type size() const { return avail - data; };
    iterator begin() { return data; };
    const_iterator begin() const { return data; };
    iterator end() { return avail; };
    const_iterator end() const { return avail; }; 
private:
    iterator data;
    iterator avail;
    iterator limit;
    std::allocator<T> alloc;
    void create();
    void create(size_type, const T&);
    void create(const_iterator, const_iterator);
    void uncreate();
    void grow();
    void unchecked_append(const T&);
};

/*
    Vec<T>::operator=
        Assignment operator
*/
template <class T>
Vec<T>& Vec<T>::operator=(const Vec& rhs)
{
    //  Put source code below
	if(this != &rhs)
	{
	  uncreate();
	  create(rhs.begin(), rhs.end());
	}
	
	return *this;

}

/*
    Vec<T>::create()
        Initialize function (default)
*/
template <class T>
void Vec<T>::create()
{
    //  Put source code below
	data = nullptr;
	avail = nullptr;
	limit = nullptr;
}

/*
    Vec<T>::create()
        Initialize function with size and value
*/
template <class T>
void Vec<T>::create(size_type n, const T& val)
{
    //  Put source code below
    data = alloc.allocate(n);
    limit = data + n;
    avail = data + n;
    std::uninitialized_fill(data, limit, val);
}

/*
    Vec<T>::create()
        Initialize function with iterators
*/
template <class T>
void Vec<T>::create(const_iterator i, const_iterator j)
{
    //  Put source code below
    size_type n = j - i;
    data = alloc.allocate(n);
    limit = data + n;
    avail = data + n;
    std::uninitialized_copy(i, j, data);
	
}

/*
    Vec<T>::uncreate()
        Finalize function
*/
template <class T>
void Vec<T>::uncreate()
{
    //  Put source code below
        if (data) 
      {
        for (iterator p = data; p != avail; ++p)
        {
            p->~T();
        }
        alloc.deallocate(data, avail - data);
      }
    data = avail = limit = nullptr;
}

/*
    Vec<T>::grow()
        Increase data size
*/
template <class T>
void Vec<T>::grow()
{
    //  Put source code below
  size_type new_size = std::max(size_type(2* (limit -data)), size_type(1));
    iterator new_data = alloc.allocate(new_size);
    iterator new_avail = std::uninitialized_copy(data, avail, new_data);
    uncreate();
    data = new_data;
    avail = new_avail;
    limit = data + new_size;
}

/*
    Vec<T>::unchecked_append()
        Append data  
*/
template <class T>
void Vec<T>::unchecked_append(const T& val)
{
    //  Put source code below

	alloc.construct(avail, val);
	++avail;
}

/*
    main()
*/
int main(int argc, char *argv[])
{
    Vec<int> c1;
    Vec<int> c2( 8 );
    Vec<int> c3( 4, 1 );
    Vec<int> c4( c3 );
    Vec<int>::iterator i;
    int j;

    //  Check for default constructor and iterator
    std::cout << "c1: #1" << std::endl;
    for(i = c1.begin(); i != c1.end(); ++i){
        std::cout << *i << " ";
    }
    std::cout << std::endl;

    //  Check for constructor with size, and operator[] for read
    std::cout << "c1: #2" << std::endl;
    c1.push_back( 0 );
    for( j = 0; j != c1.size(); ++j ){
        std::cout << c1[ j ] << " ";
    }
    std::cout << std::endl;
    
    //  Check for constructor with size
    std::cout << "c2: #1" << std::endl;
    for( i = c2.begin(); i != c2.end(); ++i ){
        std::cout << *i << " ";
    }
    std::cout << std::endl;
    
    //  Check for constructor with size and value
    std::cout << "c3: #1" << std::endl;
    for( j = 0; j != c3.size(); ++j ){
        std::cout << c3[ j ] << " ";
    }
    std::cout << std::endl;
  
    //  Check for constructor with another container
    std::cout << "c4" << std::endl;
    for( j = 0; j != c4.size(); ++j ){
    std::cout << c4[ j ] << " ";
    }
    std::cout << std::endl;
  
    //  Check for operator[] for write
    c3[0] = 0; 
    c3[1] = 1;
    c3[2] = 2;
    c3[3] = 3;
    std::cout << "c3: #2" << std::endl;
    for( j = 0; j != c3.size(); ++j ){
        std::cout << c3[ j ] << " ";
    }
    std::cout << std::endl;

    //  Check for operator =
    c2 = c3;
    std::cout << "c2: #2" << std::endl;
    for( j = 0; j != c2.size(); ++j ){
        std::cout << c2[ j ] << " ";
    }
    std::cout << std::endl;
  
    return(0);
}
