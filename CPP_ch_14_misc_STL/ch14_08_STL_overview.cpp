
/*  ------------------------    chapter    ------------------------


Standard Template Library (STL)
STL is a complex piece of software engineering that uses some of C++'s most sophisticated features. The STL is a large library, and not all of its features can be described in this chapter. The overview presented here is intended to familiarize you with its basic operation, design philosophy, and programming fundamentals. Sometimes STL may look more complicated than it actually is.
The STL provides general-purpose, templatized classes and functions that implement many popular and commonly used algorithms and data structures.
For example, it includes support for vectors, lists, queues, and stacks. It also defines various routines that access them. 
Because the STL is constructed from template classes, the algorithms and data structures can be applied to nearly any type of data.

14.8 An Overview Of STL
There are three main items at the core of the STL, these are: containers, algorithms, and iterators. These items work in conjunction with one another to provide off-the-shelf solutions to a variety of programming problems.
Containers: Containers are objects that hold other objects. Containers are the STL objects that actually store data. There are several different types of containers. The containers defined by the STL are shown in following TABLE. Also shown are the headers you must include to use each container. 

Container	Description	Required Header
bitset	A set of bits 	<bitset>
deque	A double-ended queue 	<deque>
list	A linear list 	<list>
map	Stores key/value pairs in which each key is associated with only one value	<map>
multimap	Stores key/value pairs in which one key can be associated with two or more values	<map>
multiset	A set in which each element is not necessarily unique	<set>
priority_queue	A priority queue 	<queue>
queue	A queue 	<queue>
set	A set in which each element is unique 	<set>
stack	A stack 	<stack>
vector	A dynamic array	<vector>
The string class, which manages character strings, is also a container, but it is discussed later in this chapter.
Each container class defines a set of functions that can be applied to the container. For example, 
A list  container includes functions that insert, delete, and merge elements. 
A stack  container includes functions that push and pop values.
Associative containers: In addition to the basic containers, the STL also defines associative containers, which allow efficient retrieval of values based on keys. For example, the map class defines a map that provides access to values with unique keys. Thus, a map stores a key/value pair and allows a value to be retrieved when its key is given.
Algorithms: Algorithms act on containers. Some of the services algorithms perform are initializing, sorting, searching, and transforming the contents of containers. Many algorithms operate on a sequence, which is a linear list of elements within a container.
Iterators: Iterators are objects that are, more or less, pointers. They used for cycle through the contents of a container in much the same way that a pointer used for cycle through an array. Iterators are declared using the iterator type defined by the various containers. The five types of iterators are:

Iterator	Access Allowed
	Random access		Stores and retrieves values. Elements can be accessed randomly
	Bidirectional		Stores and retrieves values. Forward and backward moving.
	Forward		Stores and retrieves values. Forward moving only.
	Input		Retrieves but does not store values. Forward moving only
	Output		Stores but does not retrieve values. Forward moving only
In general, an iterator that has greater access capabilities can be used in place of one that has lesser capabilities. For example, a forward iterator can be used in place of an input iterator.
Iterators are handled just like pointers. We can increment(++) and decrement(--) them. We can apply the *  operator.  
reverse iterators: Reverse iterators are either bidirectional or random-access iterators that move through a sequence in reverse direction. Thus, if a reverse iterator points to the end of a sequence, incrementing that iterator will cause it to point to one element before the end.
Following iterator types will be used later in this chapter.
Term	BiIter	ForIter	InIter	OutIter	RandIter
Iterator Type	Bidirectional iterator	Forward iterator	Input iterator	Output iterator	Random-access iterator
STL also relies upon several other standard components for support. Important among these are allocators, predicates, and comparison functions.
Allocator : Each container has an allocator defined for it. Allocators manage memory allocation for containers. The default allocator is an object of class allocator, but you can define your own allocators for specialized applications. For most uses, the default allocator is sufficient.
Predicate: Some algorithms and containers use a special type of function called a predicate. There are two type of predicates: 
unary: A unary predicate takes one argument  	binary: a binary predicate has two arguments.
These functions return true/false; the conditions that make them return true/false are defined by the programmer. 
Type notation: In this chapter, when a unary predicate function is used, it will be notated with the type UnPred. When a binary predicate is used, it will be of type BinPred. 
In a binary predicate, the arguments are always in the order of first, second. 
For both unary and binary, the arguments will be the same type as the objects being stored by the container.
Comparison function: Comparison function is a special type of binary predicate that compares two elements, this type of predicate returns true if its first argument is less than its second. 
Comparison functions are used by some algorithms and classes and it will be notated by the type Comp.
The C++ STL includes the <utility> and <functional> headers, which provide support for the STL. For example,  <utility> contains the definition of the template class pair, which can hold a pair of values. 
Templates in <functional> help to construct objects that define operator(). These are called function objects, and they can be used in place of function pointer in many places. Some predefined function objects declared within <functional> are: 

plus	minus	multiplies	divides	modulus	negate	equal_to	not_equal_to
greater	greater_equal	less	less_equal	logical_and	logical_or	logical_not	
Most widely used function object is less, which determines whether the value of one object is less than the value of another. 
Function objects can be used in place of actual function pointers in the STL algorithms. Using function objects rather than function pointers allows the STL to generate more efficient code. 

Note: Function objects are not difficult but we for now we have to skip this.



*/  
