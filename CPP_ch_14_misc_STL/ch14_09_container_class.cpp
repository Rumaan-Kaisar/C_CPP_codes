
/*  ------------------------    chapter    ------------------------

14.9 Type Names (Placeholder Types) For Container Classes
Because the names of the placeholder types in a template class declaration are arbitrary, the container classes declare typedefed versions of these types (typedef is a C specifier. Recall typedef 7.6). This makes the type names concrete. Some of the most common typedef names are:
typedef	Name Description	typedef	Name Description
reference	A reference to an element	size_type	An integral type equivalent to size t
iterator	An iterator	const_reference	A const reference to an element
const_iterator	A const iterator	value_type	The type of a value stored in a container
reverse_iterator	A reverse iterator	key_compare	The type of a function that compares two keys
const_reverse_iterator	A const reverse iterator	key_type	The type of a key
allocator_type	The type of the allocator	value_compare	The type of a function that compares two values


*/  
