#ifndef __smart
#define __smart

#include <vector>

#define instanceof(instance,T) ( dynamic_cast<T>(instance) )
#define array_size(A) ( sizeof (A) / sizeof (A)[0]  )

class counted_object {

 public:

  virtual ~counted_object() {
  }

  counted_object& operator = (counted_object const &) {
    return *this;
  }

  void obtainReference() {
    ++refCount;
  }

  void releaseReference() {
    if(--refCount == 0)
      delete this;
  }

 protected:

  counted_object()
  :refCount(0) { }

  counted_object(counted_object const &)
  :refCount(0) { }

 private:

  unsigned int refCount;
};


template <class T>
class smart_object : public counted_object {

 public:

  smart_object(T *p) : ptr(p) {
  }

  virtual ~smart_object() {
    delete ptr;
    ptr= 0;
  }

  const T* get() const {
    return ptr;
  }

  T* get() {
    return ptr;
  }

 private:

  T *ptr;
};

template <class T>
class smart: public counted_object
{
 public:

  typedef smart< std::vector< smart<T> >  > array;
  typedef typename std::vector< smart<T> >::iterator iterator;

  static array alloc(int n) {
    return array ( new std::vector< smart >(n) );
  }

  static array do_array(int n,smart smarts[]);

  smart(T *p= 0) : proxy(new smart_object<T>(p)) {
    init();
  }

  smart(smart const &rhs) : proxy(rhs.proxy) {
    init();
  }

  virtual ~smart() {
    fini();
  }

  smart & operator = (smart<T> const & rhs) {
    if (proxy != rhs.proxy) {
      fini();
      proxy = rhs.proxy;
      init();
    }
    return *this;
  }

  smart & operator = (T *rhs) {
    if (proxy->get() != rhs) {
      fini();
      proxy = new smart_object<T>(rhs);
      init();
    }
    return *this;
  }

  T const * get() const {
    return proxy->get();
  }

  T* get() {
    return proxy->get();
  }

  T const* operator -> () const {
    return get();
  }

  T* operator -> () {
    return get();
  }

  T& operator * () {
    return *get();
  }

  T const & operator * () const {
    return *get();
  }


  bool is_null() const {
    return get() == 0;
  }

  template <class Y>
  smart(smart<Y> const & rhs)
  :proxy(new smart_object<T>(const_cast<Y*>(rhs.get()))) {
    init();
  }

  template <class Y>
  smart<T> & operator= (smart<Y> const & rhs) {
    if(get() != const_cast<Y*>(rhs.get())) {
      fini();
      proxy = new smart_object<T>(const_cast<Y*>(rhs.get()));
      init();
    }
    return *this;
  }

 private:

  smart_object<T> *proxy;

  void init() {
    if(proxy)
      proxy->obtainReference();
  }

  void fini() {
    if (proxy)
      proxy->releaseReference();
  }
};

template <class T>
typename smart<T>::array smart<T>::do_array(int n,smart<T> smarts[]) {
 array ret_array= alloc(n);
 for(int i=0;i<n;i++)
   (*ret_array)[i]= smarts[i];
 return ret_array;
}


template <class T>
inline bool
operator ==
(smart<T> const & lhs, smart<T> const & rhs) {
  return lhs.get() == rhs.get();
}

template <class T>
inline bool
operator !=
(smart<T> const & lhs, smart<T> const & rhs) {
  return lhs.get() != rhs.get();
}

template <class T>
inline bool
operator ==
(smart<T> const & lhs, T const * p) {
  return lhs.get() == p;
}

template <class T>
inline bool operator !=
(smart<T> const & lhs, T const * p) {
  return lsh.get() != p;
}

template <class T>
inline bool operator ==
(T const * p, smart<T> const & rhs) {
  return p == rhs.get();
}

template <class T>
inline bool operator !=
(T const * p, smart<T> const & rhs) {
  return p != rhs.get();
}

#endif

