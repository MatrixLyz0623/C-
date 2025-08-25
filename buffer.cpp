#include <algorithm>
#include <cstddef>
#include <utility>
#include <stdexcept>


class Buffer {
private:
    int n_;
    int* p_;
public:
    Buffer():n_(0),p_(nullptr){};
    explicit Buffer(int n):n_(n),p_(n? new int[n]:nullptr){};
    Buffer(const Buffer& rhs):n_(rhs.n_),p_(rhs.n_ ? new int[rhs.n_]:nullptr){
        std::copy(rhs.p_, rhs.p_ + rhs.n_, p_);
    }

    Buffer(Buffer&& rhs) noexcept :n_(rhs.n_),p(rhs.p_) 
    {
        rhs.n_ = 0;
        rhs.p_ = nullptr;
    }

    Buffer& operator=(Buffer rhs)
    {
        swap(rhs);
        return *this;
    }

    void swap(Buffer &rhs)
    {
        using std::swap;
        swap(n_, rhs.n_);
        swap(p_, rhs.p_);
    }

    ~Buffer(){
        this->n_ = 0;
        delete []this->p_;
    }

  std::size_t size() const noexcept { return n_; }
  int* data() noexcept { return p_; }
  const int* data() const noexcept { return p_; }

  int& operator[](std::size_t i) {
    if (i >= n_) throw std::out_of_range("Buffer");
    return p_[i];
  }
  const int& operator[](std::size_t i) const {
    if (i >= n_) throw std::out_of_range("Buffer");
    return p_[i];
  }

};

inline void swap(Buffer& a, Buffer& b) noexcept { a.swap(b); }

