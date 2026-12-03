/*
List two ways that a pointer can be misused in potentially disastrous
ways. Give examples.

*/

/*
1. Using uninitialized pointers.
eg int* p;
   *p = 4; //WRONG, p is unitialized
2. Trying to delete something twice, or trying to access deleted memory
eg  int *p = new int;
delete p; //OK
delete p; // NOT OK
*/