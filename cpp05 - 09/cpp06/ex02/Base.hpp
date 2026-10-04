#ifndef BASE_HPP
#define BASE_HPP

/*
    Base has ONLY a public virtual destructor (that's what the subject asks).

    Why virtual?
    - It makes Base "polymorphic" -> dynamic_cast can check the REAL type at runtime.
    - "delete basePointer;" also cleans up the child (A, B or C) correctly.
*/
class Base
{
	public:
		virtual ~Base();
};

#endif
