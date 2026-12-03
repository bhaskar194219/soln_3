/*
Why did we define two versions of find() in §15.8?

*/

/*
We defined two versions of find(), 
1st one could be used on lists which we need to regularly modify
2nd one was for lists which should are constant and should not be modified, and would reject the find() function unless 
it had const after the arguments.
*/