
/*  ------------------------    chapter    ------------------------

14.10 VECTORS
Limitations of an array and purpose of "vector": The main limitation of C++ array is that the size of an array is fixed at compile time and cannot be adjusted at run time to accommodate changing program conditions. A vector solves this problem by allocating memory as needed. 
The vector class supports a dynamic array. This is an array that can grow as needed. Vector also supports Random Access.
Although a vector is dynamic, the subscripting operator [ ] is defined for vector and you can still use the standard array subscript notation  to access its elements.
These comparison operators are defined for vector:	 ==, <, <=, !=, >, >=
The template specification for vector: 	

template <class T, class Allocator = allocator<T>> class vector

Here T is the type of data being stored 	Allocator specifies the allocator, which defaults to the standard allocator
vector has the following constructors :
This form constructs an empty vector :           explicit vector(const Allocator &a=Allocator() );
The second form constructs a vector that has num elements with the value val. The value of val can be allowed to default : 
   explicit vector(size_type num, const T &val=T(), const Allocator &a=Allocator() );
 The third form constructs a vector that contains the same elements as ob.
vector( const vector<T, Allocator> &ob);
The fourth form constructs a vector that contains the elements in the range specified by the iterators start and end. (This constructor uses specific instance):
  template<class InIter> vector(InIter start, InIter end, const Allocator &a=Allocator());
Any object-type that will be stored in a vector must define a default constructor. It must also define the < and == operations. 
Some examples about declaring a vector :	
vector <int> iv; 		/* creates a zero - length int vector */ 
vector <char> cv(5); 	/* creates a 5- element char vector */ 
vector <char> cv(5, 'x'); 	/* initializes a 5- element char vector */ 
vector <int> iv2(iv); 	/* creates an int vector from an int vector */ 
The member functions defined by vector are shown in following Table. 
Member Function (template portion in different line)	Description
reference at(size_type i);	const_reference at(size_type i) const;	Returns a reference  to an element specified by i.
reference back();	const_reference back() const;	Returns a reference  to the last element in the vector.
reference front();	const_reference front() const;	Returns a reference  to the first element in the vector.
reference  operator[ ](size_type i ) const;
const_reference  operator[ ](size_type i ) const;	Returns a reference  to the element specified by i.

iterator begin();	const_iterator begin() const;	Returns an iterator  to the first element in the vector.
iterator end();	const_iterator end() const;	Returns an iterator  to the end of the vector.
reverse_iterator rbegin();	const_reverse_iterator rbegin() const;	Returns a reverse iterator  to the end of the vector.
reverse_iterator rend();	const_reverse_iterator rend() const;	Returns a reverse iterator  to the start of the vector.
template<class InIter> void assign(InIter start, InIter end);	Assigns the vector the sequence defined by start and end.
template<class Size, class T> void assign(Size num, const T &val=T());	Assigns the vector num elements of value val.
template<class InIter> void insert(iterator i, InIter start, InIter end);
	Inserts the sequence defined by start and end immediately before the element specified by i.
void insert(iterator i, size_type num, const T &val)	Inserts num copies of val immediately before the element specified by i.
iterator insert(iterator i, const T &val=T());	Inserts val immediately before element specified by i. An iterator to element is returned.
iterator erase(iterator start, iterator end);	Removes elements in range start to end. Returns an iterator to element after last element removed.
iterator erase(iterator i );	Removes element pointed to by i. Returns an iterator to element after the one removed.
void clear(); 	Removes all elements from the vector.
bool empty() const;	Returns true if the invoking vector is empty and false otherwise.
void pop_back(); 	Removes the last element in the vector.
void push_back(const T &val);	Adds an element with the value specified by val to the end of the vector.
void resize(size_type, num, T val=T());	Changes the size of the vector to that specified by num. If the vector must be lengthened, elements with the value specified by val are added to the end.
size_type capacity() const;
	Returns the current capacity of the vector. This is the number of elements it can hold before it will need to allocate more memory.
size_type max_size() const;	Returns the maximum number of elements that the vector can hold.
size_type size() const;	Returns the number of elements currently in the vector.
allocator_type get_allocator() const; 	Returns the vector's allocator.
void reserve(size_type num);	Sets the capacity of the vector so that it is equal to at least num.
void swap( vector<T, Allocator> &ob)	Exchanges the elements stored in the invoking vector with those in ob.
Some of the most important member functions are:
size():It returns the current size of the vector. This function is quite useful because it allows you to determine the size of a vector at run time. Remember, vectors will increase in size as needed, so the size of a vector must be determined during execution, not during compilation.
begin():The begin() function returns an iterator to the start of the vector. 
end():The end() function returns an iterator to the end of the vector. 
push_back():The push_back() function puts a value onto the end of the vector. If necessary, the vector is increased in length to accommodate the new element. 
insert():You can also add elements to the middle using insert(). 
erase():You can remove elements from a vector using erase().

Note: 
As explained, iterators are similar to pointers, and it is through the use of the begin() and end() functions that you obtain an iterator to the beginning and end of a vector.
A vector can also be initialized. In any event, once a vector contains elements, you can use array subscripting to access or modify those elements. 
Example 1: Folllowing illustrates the basic operation of a vector.
# include <iostream >
# include <vector >
using namespace std;
int main(){	vector <int> v; 			/* create zero - length vector */ 
int i;

cout << " Size = " << v.size() << endl ; 	/* display original size of v */ 

/* put values onto end of vector vector will grow as needed */
for(i=0; i<10; i++) v.push_back(i);
cout << " Size now = " << v.size() << endl ; 	/* display current size of v */ 

cout << " Current contents :\n";
for(i=0; i<v.size(); i++) cout<< v[i] << " "; 	/* display contents of vector */ 
cout << endl ;

/* put more values onto end of vector again , vector will grow as needed */
for(i=0; i <10; i++) v.push_back(i+10) ;
cout << " Size now = " << v.size() << endl; 	/* display current size of v */ 
cout << " Current contents :\n";
for(i=0; i<v.size(); i++) cout<< v[i] << " "; 	/* display contents of vector */ 
cout << endl ;

for(i=0; i<v.size(); i++) v[i] = v[i] + v[i]; 	/* change contents of vector */
cout << " Current contents :\n";
for(i=0; i<v.size(); i++) cout<< v[i] << " "; 	/* display contents of vector */ 
cout << endl ;

return 0;}
output:  	Size = 0
Size now = 10
Current contents:
0 1 2 3 4 5 6 7 8 9
Size now = 20
0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19
Current contents:
0 2 4 6 8 10 12 14 16 18 20 22 24 26 28 30 32 34 36 38
In main(), an integer vector v is created. Since no initialization is used, it is an empty vector with an initial capacity of zero.
The program confirms it's a zero-length vector by calling the size() member function.
Next, ten elements are added to the end of v with the member function push_back(). This causes v to grown in order to accommodate the new elements. Its new size after these additions is 10. Then, the contents of v are displayed. Notice that the standard array subscripting notation is employed. 
Next, ten more elements are added and v automatically increased in size to handle them. 
Finally, the values of v's elements are altered using standard subscripting notation.
Notice that the loops that display the contents of v use as their target v.size(). 
One of the advantages that vectors have over arrays is that it is possible to find the current size of a vector. 
Example 2: We know that arrays and pointers are tightly linked in C++ also array can be accessed either through subscripting or through a pointer. Similarly in STL vectors (in place of array) and iterators (in place of pointer) are linked and we can access the members of a vector by using  subscripting or by using  an  iterator. 
int main(){ vector <int> v; 	        	        /* create zero - length vector */ 
	      int i;
        for(i=0; i<10; i++) v.push_back(i);         /* push values into a vector */ 
        for(i=0; i<10; i++) cout << v[i] << " ";   /* accessing vector via subscript */ 
	      cout << endl ;	/* access via iterator */
vector <int> :: iterator p; 	      /* iterator declaration */
p = v.begin(); 		      /* initializing iterator */
while (p != v.end()) { cout << *p << " ";
		       p++; }
return 0; }
v is initially created with zero length. push_back() puts values onto the end of the vector, expanding its size as needed.
Notice how the iterator p is declared. The type iterator is defined by the container classes. Thus, to obtain an iterator for a particular container: simply qualify iterator with the name of the container. 
p is initialized to point to the start of the vector by using the begin(). begin() returns an iterator to the start of the vector. 
This iterator can then be used to access the vector an element at a time by incrementing it as needed. Which is similar to the way that a pointer can be used to access the elements of an array. 
To determine the end of the vector, the end() is employed. end() returns an iterator to the location that is one past the last element in the vector. Thus, when p equals v.end(), the end of the vector has been reached.

Example 3: you can insert elements into the middle using the insert() function. You can also remove elements using erase().
int main() { vector <int> v(5, 1); /* create 5-element vector of 1's */ 
int i;

cout << "Size = " << v.size() << endl ; 
cout << " Original contents :\n";
for (i=0; i<v.size(); i++) cout << v[i] << " ";	        /* display original contents */
cout << endl << endl ;

vector <int> :: iterator p = v.begin(); /* declaring iterator p and initializing it */
p += 2; 					        /* point to 3rd element */ 
v.insert(p, 10, 9); 			              /* insert 10 elements with value 9 */ 
	cout << "Size after insert =" << v.size() << endl ;
cout << "Contents after insert :\n";
for (i=0; i<v.size(); i++) 
           cout<< v[i] << " ";  /* show changed contents */ 
cout << endl << endl 

/* remove those elements */
p = v.begin();
p += 2; 		      /* point to 3rd element */ 
v.erase(p, p +10) ;       /* remove next 10 elements */ 
cout << " Size after erase = " << v.size() << endl ;
cout << " Contents after erase :\n";
for (i=0; i<v.size(); i++) 
            cout << v[i] << " ";        /* show final contents */ 
cout << endl ;
return 0;}
output: 	Size = 5
		Original contents:
		1 1 1 1 1
		Size after insert = 15 	Contents after insert:
1 1 9 9 9 9 9 9 9 9 9 9 1 1 1
Size after erase = 5
Contents after erase:
1 1 1 1 1	 
Example 4: comparison operators need to be defined for user defined classes: Here is an example that uses a vector to store objects of a programmer-defined class.
Notice that the class defines the default constructor and that overloaded versions of < an == are provided. 
Note: depending upon how your compiler implements the STL, other comparison operators might need to be defined.
class Demo{ double d;
	public :
	        Demo() { d = 0.0; }
	        Demo(double x) { d = x; }
	
/* advanced "=" overloading. recall 11.13*/
	        Demo &operator=(double x) { d = x; return *this; }
	        double getd() { return d; }
	};

bool operator<( Demo a, Demo b){ return a.getd() < b.getd(); }
bool operator==( Demo a, Demo b){ return a.getd() == b.getd(); }	int main(){ vector <Demo> v;
	      int i;
	      for(i=0; i<10; i++)v.push_back( Demo (i /3.0) );
	      for(i=0; i<v.size(); i++) cout << v[i].getd() << " ";
	      cout << endl ;

	      for(i=0; i<v.size(); i++) v[i] = v[i].getd()*2.1;
	      for(i=0; i<v.size(); i++) cout << v[i].getd() << " ";
return 0;}
 	
output:
0 0.333333 0.666667 1 1.33333 1.66667 2 2.33333 2.66667 3
0 0.7 1.4 2.1 2.8 3.5 4.2 4.9 5.6 6.3



*/


