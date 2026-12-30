// 32b06a 32b07e 32b0c0 32b0c8 32b0de 32b0ec 32b0fe 32b13c 32b156  start 0
template<class T> struct op3_t { typedef T t; };
void op3_use0(op3_t<boost::detail::sp_counted_base >::t *o) { o->destroy(); } 
void op3_use1(op3_t<boost::detail::sp_counted_base >::t *o) { o->release(); } 
void op3_use2(op3_t<boost::detail::sp_counted_impl_p<char> >::t *o, op3_t<void* const >::t *a0) { o->get_deleter(*a0); } 
typedef boost::detail::sp_counted_impl_p<char> op3_c3; void op3_use3(op3_c3 *o) { o->~sp_counted_impl_p(); } 
typedef boost::detail::sp_counted_impl_p<char> op3_c4; void op3_use4(op3_c4 *o) { o->~sp_counted_impl_p(); } 
void op3_use5(op3_t<boost::detail::sp_counted_impl_p<char> >::t *o) { o->dispose(); } 
void op3_use6(void *o, op3_t<char* >::t *a0) { ::new (o) op3_t<boost::detail::shared_count >::t(*a0); } 
void op3_use7(void *o, op3_t<char* >::t *a0) { ::new (o) op3_t<boost::shared_ptr<char> >::t(*a0); } 
void op3_use8(op3_t<boost::shared_ptr<char> >::t *o, op3_t<char* >::t *a0) { o->reset<char>(*a0); } 
void op3_use5000(op3_t<boost::detail::sp_counted_base >::t *o) { o->destroy(); } 
void op3_use5001(op3_t<boost::detail::sp_counted_base >::t *o) { o->release(); } 
void op3_use5002(op3_t<boost::detail::sp_counted_impl_p<char> >::t *o, op3_t<void* const >::t *a0) { o->get_deleter(*a0); } 
typedef boost::detail::sp_counted_impl_p<char> op3_c5003; void op3_use5003(op3_c5003 *o) { o->~sp_counted_impl_p(); } 
typedef boost::detail::sp_counted_impl_p<char> op3_c5004; void op3_use5004(op3_c5004 *o) { o->~sp_counted_impl_p(); } 
void op3_use5005(op3_t<boost::detail::sp_counted_impl_p<char> >::t *o) { o->dispose(); } 
void op3_use5006(void *o, op3_t<char* >::t *a0) { ::new (o) op3_t<boost::detail::shared_count >::t(*a0); } 
void op3_use5007(void *o, op3_t<char* >::t *a0) { ::new (o) op3_t<boost::shared_ptr<char> >::t(*a0); } 
void op3_use5008(op3_t<boost::shared_ptr<char> >::t *o, op3_t<char* >::t *a0) { o->reset<char>(*a0); } 

