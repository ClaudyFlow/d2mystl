export module mySTL.list;
import std;

import mySTL.iterator;
import mySTL.range;

namespace mySTL::impl {

template <typename T>
struct ListNode {
    T value {};
    ListNode* prev { nullptr };
    ListNode* next { nullptr };
};

} // namespace mySTL::impl

export namespace mySTL {

template <typename T>
class List {
public:
    using ValueType = T;
    using Reference = T&;
    using ConstReference = const T&;
    using Pointer = T*;
    using ConstPointer = const T*;
    using SizeType = std::size_t;

    class Iterator {
    public:
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using reference = T&;
        using pointer = T*;
        using iterator_category = std::bidirectional_iterator_tag;

        constexpr Iterator() noexcept = default;
        constexpr explicit Iterator(impl::ListNode<T>* node) noexcept
            : node_ { node } {}

        constexpr T& operator*() const noexcept {
            return node_->value;
        }

        constexpr T* operator->() const noexcept {
            return std::addressof(node_->value);
        }

        constexpr Iterator& operator++() noexcept {
            node_ = node_->next;
            return *this;
        }

        constexpr Iterator operator++(int) noexcept {
            Iterator tmp { *this };
            ++(*this);
            return tmp;
        }

        constexpr Iterator& operator--() noexcept {
            node_ = node_->prev;
            return *this;
        }

        constexpr Iterator operator--(int) noexcept {
            Iterator tmp { *this };
            --(*this);
            return tmp;
        }

        friend constexpr bool operator==(const Iterator& lhs, const Iterator& rhs) noexcept {
            return lhs.node_ == rhs.node_;
        }

        friend constexpr bool operator==(const Iterator& lhs, const typename List<T>::ConstIterator& rhs) noexcept {
            return lhs.node_ == rhs.node_;
        }

    private:
        impl::ListNode<T>* node_ { nullptr };
    };

    class ConstIterator {
    public:
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using reference = const T&;
        using pointer = const T*;
        using iterator_category = std::bidirectional_iterator_tag;

        constexpr ConstIterator() noexcept = default;
        constexpr explicit ConstIterator(const impl::ListNode<T>* node) noexcept
            : node_ { node } {}

        constexpr explicit ConstIterator(const Iterator& it) noexcept
            : node_ { it.node_ } {}

        constexpr const T& operator*() const noexcept {
            return node_->value;
        }

        constexpr const T* operator->() const noexcept {
            return std::addressof(node_->value);
        }

        constexpr ConstIterator& operator++() noexcept {
            node_ = node_->next;
            return *this;
        }

        constexpr ConstIterator operator++(int) noexcept {
            ConstIterator tmp { *this };
            ++(*this);
            return tmp;
        }

        constexpr ConstIterator& operator--() noexcept {
            node_ = node_->prev;
            return *this;
        }

        constexpr ConstIterator operator--(int) noexcept {
            ConstIterator tmp { *this };
            --(*this);
            return tmp;
        }

        friend constexpr bool operator==(const ConstIterator& lhs, const ConstIterator& rhs) noexcept {
            return lhs.node_ == rhs.node_;
        }

        friend constexpr bool operator==(const ConstIterator& lhs, const Iterator& rhs) noexcept {
            return lhs.node_ == rhs.node_;
        }

    private:
        const impl::ListNode<T>* node_ { nullptr };
    };

    List() {
        sentinel_.prev = &sentinel_;
        sentinel_.next = &sentinel_;
    }

    List(const List& other) : List() {
        for (const auto& v : other) {
            push_back(v);
        }
    }

    List(List&& other) noexcept : List() {
        swap(other);
    }

    List& operator=(const List& other) {
        if (this == &other) {
            return *this;
        }
        clear();
        for (const auto& v : other) {
            push_back(v);
        }
        return *this;
    }

    List& operator=(List&& other) noexcept {
        if (this == &other) {
            return *this;
        }
        clear();
        swap(other);
        return *this;
    }

    ~List() {
        clear();
    }

    constexpr SizeType size() const noexcept {
        return size_;
    }

    constexpr bool empty() const noexcept {
        return size_ == 0;
    }

    void push_back(const T& value) {
        insert_before(&sentinel_, value);
    }

    void push_back(T&& value) {
        insert_before(&sentinel_, std::move(value));
    }

    void push_front(const T& value) {
        insert_before(sentinel_.next, value);
    }

    void push_front(T&& value) {
        insert_before(sentinel_.next, std::move(value));
    }

    void insert_front(const T& value) {
        insert_before(sentinel_.next, value);
    }

    void insert_front(T&& value) {
        insert_before(sentinel_.next, std::move(value));
    }

    void insert_back(const T& value) {
        insert_before(&sentinel_, value);
    }

    void insert_back(T&& value) {
        insert_before(&sentinel_, std::move(value));
    }

    void pop_back() {
        erase_node(sentinel_.prev);
    }

    void pop_front() {
        erase_node(sentinel_.next);
    }

    Reference front() {
        return sentinel_.next->value;
    }

    ConstReference front() const {
        return sentinel_.next->value;
    }

    Reference back() {
        return sentinel_.prev->value;
    }

    ConstReference back() const {
        return sentinel_.prev->value;
    }

    void clear() noexcept {
        auto* node = sentinel_.next;
        while (node != &sentinel_) {
            auto* next = node->next;
            delete node;
            node = next;
        }
        sentinel_.prev = &sentinel_;
        sentinel_.next = &sentinel_;
        size_ = 0;
    }

    void swap(List& other) noexcept {
        std::swap(sentinel_.prev, other.sentinel_.prev);
        std::swap(sentinel_.next, other.sentinel_.next);
        if (sentinel_.next == &other.sentinel_) {
            sentinel_.next = &sentinel_;
            sentinel_.prev = &sentinel_;
            other.sentinel_.next = &other.sentinel_;
            other.sentinel_.prev = &other.sentinel_;
        }
        else if (other.sentinel_.next == &sentinel_) {
            other.sentinel_.next = &other.sentinel_;
            other.sentinel_.prev = &other.sentinel_;
            sentinel_.next = &sentinel_;
            sentinel_.prev = &sentinel_;
        }
        std::swap(size_, other.size_);
    }

    Iterator begin() noexcept {
        return Iterator { sentinel_.next };
    }

    ConstIterator begin() const noexcept {
        return ConstIterator { sentinel_.next };
    }

    ConstIterator cbegin() const noexcept {
        return begin();
    }

    Iterator end() noexcept {
        return Iterator { const_cast<impl::ListNode<T>*>(&sentinel_) };
    }

    ConstIterator end() const noexcept {
        return ConstIterator { &sentinel_ };
    }

    ConstIterator cend() const noexcept {
        return end();
    }

private:
    template <typename U>
    void insert_before(impl::ListNode<T>* pos, U&& value) {
        auto* node = new impl::ListNode<T> {
            std::forward<U>(value),
            pos->prev,
            pos
        };
        pos->prev->next = node;
        pos->prev = node;
        ++size_;
    }

    template <typename U>
    void insert_after(impl::ListNode<T>* pos, U&& value) {
        auto* node = new impl::ListNode<T> {
            std::forward<U>(value),
            pos,
            pos->next
        };
        pos->next->prev = node;
        pos->next = node;
        ++size_;
    }

    void erase_node(impl::ListNode<T>* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        delete node;
        --size_;
    }

    mutable impl::ListNode<T> sentinel_ {};
    SizeType size_ { 0 };
};

} // namespace mySTL
