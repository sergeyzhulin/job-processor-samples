#pragma once
#include <string>
#include <unordered_map>
#include <ostream>
#include <istream>
#include <shared_mutex>
#include "nlohmann/json.hpp"
#include "msgpack.hpp"

namespace some_namespace {

#define Declare_PooledStringPool(name) \
    class _##name##_HashStringTag_     \
    {                                  \
    };                                 \
    typedef pooled_string<_##name##_HashStringTag_> name;

template <typename T>
class pooled_string
{
public:
    pooled_string() = default;

    pooled_string(const pooled_string& h_str)
        : _ptr_string(h_str._ptr_string)
    {
    }

    explicit pooled_string(const std::string& str)
        : _ptr_string(get(str)._ptr_string)
    {
    }

    explicit pooled_string(const nlohmann::basic_json<>& json)
        : _ptr_string(get(json)._ptr_string)
    {
    }

    explicit pooled_string(const char* c_str)
        : _ptr_string(get_from_chars(c_str)._ptr_string)
    {
    }

    static pooled_string<T> get(const std::string& str)
    {
        return get_from_chars(str.c_str());
    }

    static pooled_string<T> get_from_chars(const char* chars)
    {
        std::string_view search_key = { chars };
        {
            const std::shared_lock<std::shared_timed_mutex> shared_lock(pooled_string<T>::_guard);

            const auto& result = pooled_string<T>::_strings.find(search_key);
            if (pooled_string<T>::_strings.end() != result)
            {
                return pooled_string(result->second);
            }
        }

        {
            const std::lock_guard<std::shared_timed_mutex> lock(_guard);

            const auto& result = pooled_string<T>::_strings.find(search_key);
            if (pooled_string<T>::_strings.end() != result)
            {
                return pooled_string(result->second);
            }

            std::string* p_str = new std::string(chars);
            std::string_view key = { *p_str };
            _strings.emplace(key, p_str);
            return pooled_string(p_str);
        }
    }

    static size_t count()
    {
        const std::shared_lock<std::shared_timed_mutex> lock(_guard);
        return _strings.size();
    }

    static size_t bucket_count()
    {
        const std::shared_lock<std::shared_timed_mutex> lock(_guard);
        return _strings.bucket_count();
    }

    static void rehash(int bucket_count)
    {
        const std::shared_lock<std::shared_timed_mutex> lock(_guard);
        _strings.rehash(bucket_count);
    }

    static void clear_for_tests()
    {
        const std::lock_guard<std::shared_timed_mutex> lock(_guard);
        _strings.clear();
    }

    void set(const std::string& str)
    {
        const auto& proto = get(str);
        _ptr_string = proto._ptr_string;
    }

    const std::string& std_str() const
    {
        return *_ptr_string;
    }

    const char* c_str() const
    {
        return _ptr_string->c_str();
    }

    operator std::string() const
    {
        return *_ptr_string;
    }

    size_t hash() const
    {
        return (size_t)_ptr_string;
    }

    bool empty() const
    {
        return _ptr_string == _empty._ptr_string;
    }

    size_t size() const
    {
        return _ptr_string->size();
    }

    size_t length() const
    {
        return _ptr_string->length();
    }

    void clear()
    {
        _ptr_string = _empty._ptr_string;
    }

    bool operator==(const pooled_string& pooled_string) const
    {
        return _ptr_string == pooled_string._ptr_string;
    }

    bool operator!=(const pooled_string& pooled_string) const
    {
        return _ptr_string != pooled_string._ptr_string;
    }

    bool operator<(const pooled_string& pooled_string) const
    {
        return (size_t)_ptr_string < (size_t)pooled_string._ptr_string;
    }

    template <typename Stream>
    void msgpack_pack(msgpack::packer<Stream>& msgpack_pk) const
    {
        msgpack_pk.pack(*_ptr_string);
    }

    void msgpack_unpack(msgpack::object const& msgpack_o)
    {
        _ptr_string = pooled_string<T>::get(msgpack_o.as<std::string>())._ptr_string;
    }

private:
    pooled_string(const std::string* p_string)
        : _ptr_string(p_string)
    {
    }
    const std::string* _ptr_string = _empty._ptr_string;
    static std::unordered_map<std::string_view, std::string*> _strings;
    static pooled_string _empty;
    static std::shared_timed_mutex _guard;
};

template <typename T>
std::ostream& operator<<(std::ostream& stream, const pooled_string<T>& value)
{
    stream << value.std_str();
    return stream;
}

template <typename T>
std::istream& operator>>(std::istream& stream, pooled_string<T>& value)
{
    std::string str_value;
    stream >> str_value;
    value.set(str_value);
    return stream;
}

template <typename T>
std::string operator+(const char* chars, const pooled_string<T>& value)
{
    return chars + value.std_str();
}

template <typename T>
std::string operator+(const pooled_string<T>& value, const char* chars)
{
    return value.std_str() + chars;
}

template <typename T>
std::string operator+(const std::string& str, const pooled_string<T>& value)
{
    return str + value.std_str();
}

template <typename T>
std::string operator+(const pooled_string<T>& value, const std::string& str)
{
    return value.std_str() + str;
}

template <typename T>
void to_json(nlohmann::json& json_obj, const pooled_string<T>& value)
{
    json_obj = value.std_str();
}

template <typename T>
void from_json(const nlohmann::json& json_obj, pooled_string<T>& value)
{
    value = pooled_string<T>::get(json_obj);
}

template <typename T>
pooled_string<T> pooled_string<T>::_empty = pooled_string<T>(get({})._ptr_string);

template <typename T>
std::shared_timed_mutex pooled_string<T>::_guard __attribute__((init_priority(4000)));

template <typename T>
std::unordered_map<std::string_view, std::string*> pooled_string<T>::_strings __attribute__((init_priority(4000)));

} // namespace some_namespace

namespace std {

template <typename T>
struct hash<some_namespace::pooled_string<T>>
{
    std::size_t operator()(const some_namespace::pooled_string<T>& str) const
    {
        return str.hash();
    }
};

} // namespace std
