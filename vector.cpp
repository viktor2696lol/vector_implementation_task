#include <stddef.h>
#include <utility>

template <typename T> class Vector {
private:
  T *data_;
  size_t capacity_;
  size_t size_;

public:
  Vector() : data_(nullptr), capacity_(0), size_(0) {}
  Vector(size_t size) : data_(new T[size]), capacity_(size), size_(size) {
    for (size_t i = 0; i < size_; ++i) {
      data_[i] = T();
    }
  }

  Vector(size_t size, const T &value)
      : data_(new T[size]), capacity_(size), size_(size) {
    for (size_t i = 0; i < size_; ++i) {
      data_[i] = value;
    }
  }
  Vector(const Vector &other)
      : data_(new T[other.capacity_]), capacity_(other.capacity_),
        size_(other.size_) {
    for (size_t i = 0; i < size_; ++i) {
      data_[i] = other.data_[i];
    }
  }
  Vector(Vector &&other)
      : data_(other.data_), capacity_(other.capacity_), size_(other.size_) {
    other.data_ = nullptr;
    other.capacity_ = 0;
    other.size_ = 0;
  }

  ~Vector() { delete[] data_; }

  Vector &operator=(const Vector &other) {
    if (this != &other) {
      delete[] data_;
      capacity_ = other.capacity_;
      size_ = other.size_;
      data_ = new T[capacity_];
      for (size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
      }
    }
    return *this;
  }
  Vector &operator=(Vector &&other) {
    if (this != &other) {
      delete[] data_;
      data_ = other.data_;
      capacity_ = other.capacity_;
      size_ = other.size_;
      other.data_ = nullptr;
      other.capacity_ = 0;
      other.size_ = 0;
    }
    return *this;
  }

  T &operator[](size_t idx) { return data_[idx]; }
  const T &operator[](size_t idx) const { return data_[idx]; }

  void PushBack(const T &value) {
    if (size_ >= capacity_) {
      Reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    data_[size_] = value;
    ++size_;
  }
  void PopBack() {
    if (size_ > 0) {
      --size_;
    }
  }

  T &Front() { return data_[0]; }
  T &Back() { return data_[size_ - 1]; }
  const T &Front() const { return data_[0]; }
  const T &Back() const { return data_[size_ - 1]; }

  bool IsEmpty() const { return size_ == 0; }
  size_t Size() const { return size_; }
  size_t Capacity() const { return capacity_; }

  void Reserve(size_t new_capacity) {
    if (new_capacity <= capacity_) {
      return;
    }

    T *new_data = new T[new_capacity];
    for (size_t i = 0; i < size_; ++i) {
      new_data[i] = std::move(data_[i]);
    }

    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
  }
  void Resize(size_t new_size) {
    if (new_size > capacity_) {
      Reserve(new_size);
    }
    if (new_size > size_) {
      for (size_t i = size_; i < new_size; ++i) {
        data_[i] = T();
      }
    }
    size_ = new_size;
  }
  void Resize(size_t new_size, const T &value) {
    if (new_size > capacity_) {
      Reserve(new_size);
    }
    if (new_size > size_) {
      for (size_t i = size_; i < new_size; ++i) {
        data_[i] = value;
      }
    }
    size_ = new_size;
  }

  void Clear() { size_ = 0; }

  // Iterators
  T *Begin() { return data_; }
  T *End() { return data_ + size_; }
  const T *Begin() const { return data_; }
  const T *End() const { return data_ + size_; }
};