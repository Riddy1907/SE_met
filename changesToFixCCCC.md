1.	Class ‚X' has a constructor with 1 argument that is not explicit.
    - Set the Constructor as explicit.
2.	Function parameter 'X' should be passed by reference.
    - use the parameter as ‘const [datatype]& X’ rather than ‘X’
3.	C-style pointer casting
    - rather use static_cast<X*> than C-style cast.
4.	Prefer prefix ++/-- operators for non-primitive types.
    - use i += 1 or std::advance( i,1 ) rather than i++
5.	Member variable ‘X’ is not initialized in the constructor.
    - Initialize ‘X’ within the constructor
6.	class 'X' does not have a copy constructor which is recommended since the class contains a pointer to allocated memory.
    - give ‘X’ a copy constructor.
7.	shadow variable naming
    - change the name of either of the variables
8.	float-equal warnings
    - Use of a float comparator class.
