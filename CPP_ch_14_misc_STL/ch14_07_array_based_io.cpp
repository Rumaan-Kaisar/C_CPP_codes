
/*  ------------------------    chapter    ------------------------

14.7 ARRAY-BASED I/O (Not will be used)
In addition to console and file I/O, C++ supports a full set of functions that use character arrays as the input or output device. 
Array-base I/O still operates through streams. All previous C++ I/O operation (including the binary I/O functions and the random-access functions)is applicable to array-based I/O. Before you can use array-based I/O, you must be sure to include the header <strstream> in your file. In this header are defined the classes istrstream, ostrstream, and strstream. These classes create array-based input, output, and input/output stream, respectively. 
ios is the base for these classes, so  all the functions and manipulators included in istream, ostream, and iostream are also available in those array-based I/O classes.
To use a character array for output, use this general form of the ostrstream constructor:
ostrstream ostr( char *buf, streamsize size, openmode mode = ios :: out);
Here ostr will be the stream associated with the array buf. 
The size of the array is specified by size. 	mode is simply defaulted to output, but we can use any output mode flag defined by ios. (12.7 for details.)
Once an array has been opened for output, characters will be put into the array until it is full. They array will not be overrun. Any attempt to overfill the array will result in an I/O error.
To find out how many characters have been written to the array, use the pcount() member function and  must be called  in conjunction with a stream, and it will return the number of characters written to the array, including any null terminator:
streamsize pcount();
To open an array for input, use this form of the istrstream constructor: 	istrstream( const char *buf );
buf is a pointer to the array that will be used for input. 
The input stream will be called istr. 	When input is being read from an array, eof() will return true when the end of the array has been reached.
To open an array for input/output operations, use this form of the strstream constructor:
strstream iostr( char *buf, streamsize size, openmode mode = ios::in | ios::out);
Here iostr will be an input output stream that uses the array pointed to by buf, which is size characters long.

Note:
The character-based stream classes  are still valid, but future versions of the C++ language might not support them. 
The character-based streams are also referred to as char * streams in some C++ literature.
Example 1: Here is a short example that shows how to open an array for output and write data to it:
#include <iostream>
#include <strstream>
using namespace std;
int main(){char buf[255]; 		/* output buffer */ 
	     ostrstream ostr(buf , sizeof buf); 		/* open output array */ 
	     ostr << "Array - based I/O uses streams just like ";
	     ostr << "'normal ' I/O\n" << 100;
	     ostr << ' ' << 123.23 << '\n';
		       /* you can use manipulators , too */
	ostr << hex << 100 << ' ';
	      /* or format flags */
	ostr . setf (ios :: scientific );
	ostr << dec << 123.23;
	ostr << endl << ends ;
      /* show resultant string */
	cout << buf ;
return 0; }
This program manually null-terminates the output array by using the ends manipulator. Whether the array will be automatically null terminated or not is implementation dependent, so it is best to perform this manually if null termination is important to your application.
Example 2: Here is an example of array-based input:
 int main(){ 	char buf[255] = " Hello 100 123.125 a";
istrstream istr(buf); 		/* open input array */ 
int i; 			/* for integers in buf */
char str[80]; 		/* for strings in buf */
float f; 			/* for floates in buf */
char c; 			/* for charecters in buf */
istr >> str >> i >> f >> c; 		 /* read all strings, integers, floates and charecters in buf */
cout<< str<<' '<< i <<' '<< f <<' '<< c; /* display all strings, integers, floats and charecters in buf */
return 0; }
The program reads and then redisplays the values contained in the input array buf.
Example 3: Keep in mind that an input array, once linked to a stream, will appear the same as a file. Following uses get() and the eof() function to read the contents of buf of previous example:
while( !istr.eof() ){ istr.get(c);
			  if( !istr.eof() ) cout << c;
Example 4: Following performs input and output on an array:
int main() { 	char iobuf[255];
strstream iostr(iobuf, sizeof iobuf);

iostr << " This is a test \n";
iostr << 100 << hex <<' '<< 100 << ends;

char str[80];
int i;	iostr.getline(str, 79); /* read string up to '\n' */ 
iostr >> dec >> i; /* read 100 */ 
cout << str << ' ' << i << ' ';
iostr >> hex >> i;
cout << hex << i;
return 0; }
The program first writes output to iobuf. It then reads it back. 
It first reads the entire line "This is a test" using the getline() function. It then reads the decimal value 100 and the hexadecimal value 0x64.



*/  
