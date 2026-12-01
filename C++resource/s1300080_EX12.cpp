#include <iostream>
#include <cstring>
#include <algorithm>

// Vecクラスの実装
template <class T>
class Vec {
public:
    typedef T* iterator;
    typedef const T* const_iterator;
    typedef size_t size_type;
    typedef T value_type;
    typedef T& reference;
    typedef const T& const_reference;

    Vec() { create(); }
    explicit Vec(size_type n, const T& val = T()) { create(n, val); }
    Vec(const Vec& v) { create(v.begin(), v.end()); }
    Vec<T>& operator=(const Vec& rhs) {
        if (&rhs != this) {
            uncreate();
            create(rhs.begin(), rhs.end());
        }
        return *this;
    }
    ~Vec() { uncreate(); }

    T& operator[](size_type i) { return data[i]; }
    const T& operator[](size_type i) const { return data[i]; }

    void push_back(const T& val) {
        if (avail == limit)
            grow();
        unchecked_append(val);
    }

    void clear() { uncreate(); }

    size_type size() const { return avail - data; }
    iterator begin() { return data; }
    const_iterator begin() const { return data; }
    iterator end() { return avail; }
    const_iterator end() const { return avail; }

private:
    iterator data;
    iterator avail;
    iterator limit;
    std::allocator<T> alloc;

    void create() { data = avail = limit = nullptr; }
    void create(size_type n, const T& val) {
        data = alloc.allocate(n);
        limit = avail = data + n;
        std::uninitialized_fill(data, limit, val);
    }
    void create(const_iterator i, const_iterator j) {
        data = alloc.allocate(j - i);
        limit = avail = std::uninitialized_copy(i, j, data);
    }
    void uncreate() {
        if (data) {
            iterator it = avail;
            while (it != data)
                alloc.destroy(--it);
            alloc.deallocate(data, limit - data);
        }
        data = avail = limit = nullptr;
    }
    void grow() {
        size_type new_size = std::max(2 * (limit - data), ptrdiff_t(1));
        iterator new_data = alloc.allocate(new_size);
        iterator new_avail = std::uninitialized_copy(data, avail, new_data);
        uncreate();
        data = new_data;
        avail = new_avail;
        limit = data + new_size;
    }
    void unchecked_append(const T& val) {
        alloc.construct(avail++, val);
    }
};

// Strクラスの実装
class Str {
public:
    typedef Vec<char>::size_type size_type;

    Str() {}
    Str(size_type n, char c) : data(n, c) {}
    Str(const char* cp) {
        size_type n = std::strlen(cp);
        data = Vec<char>(n, 0);
        std::copy(cp, cp + n, data.begin());
    }
    template <class In>
    Str(In b, In e) : data(e - b, 0) {
        std::copy(b, e, data.begin());
    }

    char& operator[](size_type i) { return data[i]; }
    const char& operator[](size_type i) const { return data[i]; }
    size_type size() const { return data.size(); }

    Str& operator+=(const Str& s) {
        size_type new_size = size() + s.size();
        Vec<char> new_data(new_size, 0);
        std::copy(data.begin(), data.end(), new_data.begin());
        std::copy(s.data.begin(), s.data.end(), new_data.begin() + size());
        data = new_data;
        return *this;
    }

    bool operator==(const Str& s) const {
        return size() == s.size() && std::equal(data.begin(), data.end(), s.data.begin());
    }

    bool operator!=(const Str& s) const { return !(*this == s); }

    char* begin() { return data.begin(); }
    char* end() { return data.end(); }

private:
    Vec<char> data;
};

std::ostream& operator<<(std::ostream& os, const Str& s) {
    for (Vec<char>::size_type i = 0; i < s.size(); ++i)
        os << s[i];
    return os;
}

std::istream& operator>>(std::istream& is, Str& s) {
    s = Str();
    char c;
    while (is.get(c) && isspace(c))
        ; // 空白をスキップ
    if (is) {
        do {
            s += Str(1, c);
        } while (is.get(c) && !isspace(c));
        if (is)
            is.unget();
    }
    return is;
}

Str operator+(const Str& s, const Str& t) {
    Str r = s;
    r += t;
    return r;
}

// メイン関数
int main() {
    Str s1;
    Str s2(8, 'a');
    Str s3("Hello! How are you?");
    Str s4(s3.begin(), s3.end());

    std::cout << "s1:[" << s1 << "]" << std::endl;
    std::cout << "s2:[" << s2 << "]" << std::endl;
    std::cout << "s3:[" << s3 << "]" << std::endl;
    std::cout << "s4:[" << s4 << "]" << std::endl;

    if (s3 == s4) {
        std::cout << "#1: s3 is same as s4" << std::endl;
    } else {
        std::cout << "#1: s3 is different from s4" << std::endl;
    }

    s4[0] = 'h';
    std::cout << "s4:[" << s4 << "]" << std::endl;

    if (s3 == s4) {
        std::cout << "#2: s3 is same as s4" << std::endl;
    } else {
        std::cout << "#2: s3 is different from s4" << std::endl;
    }

    std::cout << "Finished" << std::endl;

    return 0;
}
