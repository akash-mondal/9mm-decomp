// 29076  start 0
template<class T> struct op3_t { typedef T t; };
void op3_use0(op3_t<int* >::t *a0, op3_t<int* >::t *a1, op3_t<int* >::t *a2) { std::uninitialized_copy<int*, int*>(*a0, *a1, *a2); } 
void op3_use5000(op3_t<int* >::t *a0, op3_t<int* >::t *a1, op3_t<int* >::t *a2) { std::uninitialized_copy<int*, int*>(*a0, *a1, *a2); } 

