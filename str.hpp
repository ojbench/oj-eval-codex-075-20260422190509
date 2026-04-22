#pragma once
#include <algorithm>
#include <cstring>
#include <vector>

class str {
private:
    char* data_;
    size_t len_;

    void assign_from_cstr(const char* s) {
        if (!s) {
            data_ = new char[1];
            data_[0] = '\0';
            len_ = 0;
            return;
        }
        len_ = std::strlen(s);
        data_ = new char[len_ + 1];
        std::memcpy(data_, s, len_ + 1);
    }

public:
    // Default constructor: empty string
    str() : data_(nullptr), len_(0) {
        data_ = new char[1];
        data_[0] = '\0';
    }

    // Construct from single char
    explicit str(const char& c) : data_(nullptr), len_(1) {
        data_ = new char[2];
        data_[0] = c;
        data_[1] = '\0';
    }

    // Construct from rvalue const char* (treat as C string input)
    explicit str(const char*&& s_) : data_(nullptr), len_(0) {
        assign_from_cstr(s_);
    }

    // Assign from rvalue const char*
    str& operator=(const char*&& s_) {
        if (data_) delete[] data_;
        assign_from_cstr(s_);
        return *this;
    }

    // Copy constructor
    str(const str& other) : data_(nullptr), len_(other.len_) {
        data_ = new char[len_ + 1];
        std::memcpy(data_, other.data_, len_ + 1);
    }

    // Copy assignment
    str& operator=(const str& other) {
        if (this == &other) return *this;
        char* newbuf = new char[other.len_ + 1];
        std::memcpy(newbuf, other.data_, other.len_ + 1);
        if (data_) delete[] data_;
        data_ = newbuf;
        len_ = other.len_;
        return *this;
    }

    // Indexing (0-based)
    char& operator[](size_t pos) {
        return data_[pos];
    }

    // Length
    size_t len() const { return len_; }

    // Join: concatenate elements of strs separated by current string
    str join(const std::vector<str>& strs) const {
        if (strs.empty()) {
            return str();
        }
        // Calculate total length
        size_t total = 0;
        for (const auto& x : strs) total += x.len_;
        size_t sep_len = len_;
        if (strs.size() > 1) total += sep_len * (strs.size() - 1);

        str result;
        if (result.data_) delete[] result.data_;
        result.len_ = total;
        result.data_ = new char[total + 1];

        size_t pos = 0;
        for (size_t i = 0; i < strs.size(); ++i) {
            const str& cur = strs[i];
            if (cur.len_ > 0) {
                std::memcpy(result.data_ + pos, cur.data_, cur.len_);
                pos += cur.len_;
            }
            if (i + 1 < strs.size() && sep_len > 0) {
                std::memcpy(result.data_ + pos, data_, sep_len);
                pos += sep_len;
            }
        }
        result.data_[pos] = '\0';
        return result;
    }

    // Slice [l, r)
    str slice(size_t l, size_t r) const {
        if (l > r) std::swap(l, r);
        if (l > len_) l = len_;
        if (r > len_) r = len_;
        size_t newlen = (r >= l) ? (r - l) : 0;
        str res;
        if (res.data_) delete[] res.data_;
        res.len_ = newlen;
        res.data_ = new char[newlen + 1];
        if (newlen > 0) std::memcpy(res.data_, data_ + l, newlen);
        res.data_[newlen] = '\0';
        return res;
    }

    ~str() {
        delete[] data_;
    }
};
