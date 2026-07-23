export module mySTL.list;
import std;

import mySTL.iterator;
import mySTL.range;

namespace mySTL::impl {

template <typename T>
struct ListNode {
    T value{};
    ListNode* prev{nullptr};
    ListNode* next{nullptr};
};

}  // namespace mySTL::impl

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
public:
    class Iterator {
    public:
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using reference = T&;
        using pointer = T*;
        using iterator_category = std::bidirectional_iterator_tag;

        constexpr Iterator() noexcept = default;
        constexpr explicit Iterator(impl::ListNode<T>* node) noexcept : node_{node} {}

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
            Iterator tmp{*this};
            ++(*this);
            return tmp;
        }

        constexpr Iterator& operator--() noexcept {
            node_ = node_->prev;
            return *this;
        }

        constexpr Iterator operator--(int) noexcept {
            Iterator tmp{*this};
            --(*this);
            return tmp;
        }

        friend constexpr bool operator==(const Iterator& left, const Iterator& right) noexcept {
            return left.node_ == right.node_;
        }

        friend constexpr bool operator==(const Iterator& left, const typename List<T>::ConstIterator& right) noexcept {
            return left.node_ == right.node_;
        }

        friend constexpr bool operator!=(const Iterator& left, const Iterator& right) noexcept {
            return !(left == right);
        }

        friend constexpr bool operator!=(const Iterator& left, const typename List<T>::ConstIterator& right) noexcept {
            return !(left == right);
        }
    private:
        impl::ListNode<T>* node_{nullptr};
    };
public:
    class ConstIterator {
    public:
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using reference = const T&;
        using pointer = const T*;
        using iterator_category = std::bidirectional_iterator_tag;

        constexpr ConstIterator() noexcept = default;
        constexpr explicit ConstIterator(const impl::ListNode<T>* node) noexcept : node_{node} {}

        constexpr explicit ConstIterator(const Iterator& it) noexcept : node_{it.node_} {}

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
            ConstIterator tmp{*this};
            ++(*this);
            return tmp;
        }

        constexpr ConstIterator& operator--() noexcept {
            node_ = node_->prev;
            return *this;
        }

        constexpr ConstIterator operator--(int) noexcept {
            ConstIterator tmp{*this};
            --(*this);
            return tmp;
        }

        friend constexpr bool operator==(const ConstIterator& left, const ConstIterator& right) noexcept {
            return left.node_ == right.node_;
        }

        friend constexpr bool operator==(const ConstIterator& left, const Iterator& right) noexcept {
            return left.node_ == right.node_;
        }

        friend constexpr bool operator!=(const ConstIterator& left, const ConstIterator& right) noexcept {
            return !(left == right);
        }

        friend constexpr bool operator!=(const ConstIterator& left, const Iterator& right) noexcept {
            return !(left == right);
        }
    private:
        const impl::ListNode<T>* node_{nullptr};
    };
public:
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
public:
    constexpr SizeType size() const noexcept {
        return size_;
    }

    constexpr bool empty() const noexcept {
        return size_ == 0;
    }

    void push_back(const T& value) {
        insert_after_(sentinel_.prev, value);
    }

    void push_back(T&& value) {
        insert_after_(sentinel_.prev, std::move(value));
    }

    void push_front(const T& value) {
        insert_before_(sentinel_.next, value);
    }

    void push_front(T&& value) {
        insert_before_(sentinel_.next, std::move(value));
    }

    void pop_back() {
        delete_node_(sentinel_.prev);
    }

    void pop_front() {
        delete_node_(sentinel_.next);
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
        } else if (other.sentinel_.next == &sentinel_) {
            other.sentinel_.next = &other.sentinel_;
            other.sentinel_.prev = &other.sentinel_;
            sentinel_.next = &sentinel_;
            sentinel_.prev = &sentinel_;
        }
        std::swap(size_, other.size_);
    }

    Iterator begin() noexcept {
        return Iterator{sentinel_.next};
    }

    ConstIterator begin() const noexcept {
        return ConstIterator{sentinel_.next};
    }

    ConstIterator cbegin() const noexcept {
        return begin();
    }

    Iterator end() noexcept {
        return Iterator{const_cast<impl::ListNode<T>*>(&sentinel_)};
    }

    ConstIterator end() const noexcept {
        return ConstIterator{&sentinel_};
    }

    ConstIterator cend() const noexcept {
        return end();
    }

    Iterator insert(ConstIterator pos, const T& value) {
        auto* node = pos.node_;
        insert_before_(node, value);
        return Iterator{node->prev};
    }

    Iterator insert(ConstIterator pos, T&& value) {
        auto* node = pos.node_;
        insert_before_(node, std::move(value));
        return Iterator{node->prev};
    }

    Iterator erase(ConstIterator pos) {
        auto* node = pos.node_;
        auto* next = node->next;
        delete_node_(node);
        return Iterator{next};
    }

    Iterator erase(ConstIterator first, ConstIterator last) {
        while (first != last) {
            first = erase(first);
        }
        return Iterator{first.node_};
    }

    template <typename... Args>
    Reference emplace_back(Args&&... args) {
        auto* node = new impl::ListNode<T>{T{std::forward<Args>(args)...}, sentinel_.prev, &sentinel_};
        sentinel_.prev->next = node;
        sentinel_.prev = node;
        ++size_;
        return node->value;
    }

    template <typename... Args>
    Reference emplace_front(Args&&... args) {
        auto* node = new impl::ListNode<T>{T{std::forward<Args>(args)...}, &sentinel_, sentinel_.next};
        sentinel_.next->prev = node;
        sentinel_.next = node;
        ++size_;
        return node->value;
    }

    void resize(SizeType count) {
        if (count < size_) {
            while (size_ > count) {
                pop_back();
            }
        } else if (count > size_) {
            while (size_ < count) {
                push_back(T{});
            }
        }
    }

    void resize(SizeType count, const T& value) {
        if (count < size_) {
            while (size_ > count) {
                pop_back();
            }
        } else if (count > size_) {
            while (size_ < count) {
                push_back(value);
            }
        }
    }

    void assign(SizeType count, const T& value) {
        clear();
        for (SizeType i{0}; i < count; ++i) {
            push_back(value);
        }
    }

    void remove(const T& value) {
        auto it = begin();
        while (it != end()) {
            if (*it == value) {
                it = erase(it);
            } else {
                ++it;
            }
        }
    }

    void sort() {
        merge_sort_(std::less<>{});
    }

    template <typename Compare>
    void sort(Compare comp) {
        merge_sort_(comp);
    }
private:
    template <typename Compare>
    void merge_sort_(Compare comp) {
        if (size_ < 2) {
            return;
        }

        SizeType n{size_};
        for (SizeType step{1}; step < n; step *= 2) {
            impl::ListNode<T>* prev{&sentinel_};
            impl::ListNode<T>* current{sentinel_.next};

            while (current != &sentinel_) {
                impl::ListNode<T>* first{current};
                impl::ListNode<T>* first_end{advance_(first, step)};
                impl::ListNode<T>* second{first_end};
                impl::ListNode<T>* second_end{advance_(second, step)};

                if (first_end == &sentinel_) {
                    second = &sentinel_;
                    second_end = &sentinel_;
                } else if (second_end == &sentinel_) {
                    second_end = &sentinel_;
                }

                if (first_end != &sentinel_) {
                    first_end->prev = nullptr;
                }
                if (second_end != &sentinel_) {
                    second_end->prev = nullptr;
                }

                if (first == &sentinel_) {
                    prev->next = second;
                    second->prev = prev;
                    while (second != second_end && second->next != nullptr) {
                        second = second->next;
                    }
                    second->next = &sentinel_;
                    sentinel_.prev = second;
                    break;
                }

                impl::ListNode<T>* merged{merge_(first, first_end, second, second_end, comp)};
                impl::ListNode<T>* tail{tail_(merged)};

                prev->next = merged;
                merged->prev = prev;
                tail->next = &sentinel_;
                sentinel_.prev = tail;
                prev = tail;

                current = second_end;
            }
        }
    }

    static impl::ListNode<T>* advance_(impl::ListNode<T>* node, SizeType k) {
        for (SizeType i{0}; i < k && node != nullptr && node->next != nullptr; ++i) {
            node = node->next;
        }
        if (node != nullptr && node->next == nullptr) {
            return nullptr;
        }
        return node;
    }

    template <typename Compare>
    static impl::ListNode<T>* merge_(impl::ListNode<T>* a, impl::ListNode<T>* a_end, impl::ListNode<T>* b,
                                     impl::ListNode<T>* b_end, Compare comp) {
        impl::ListNode<T> dummy{};
        impl::ListNode<T>* tail{&dummy};

        while (a != a_end && b != b_end) {
            if (comp(a->value, b->value)) {
                tail->next = a;
                a->prev = tail;
                a = a->next;
            } else {
                tail->next = b;
                b->prev = tail;
                b = b->next;
            }
            tail = tail->next;
        }

        impl::ListNode<T>* rest{(a != a_end) ? a : b};
        impl::ListNode<T>* rest_end{(a != a_end) ? a_end : b_end};
        while (rest != rest_end) {
            tail->next = rest;
            rest->prev = tail;
            tail = rest;
            rest = rest->next;
        }
        tail->next = nullptr;
        if (dummy.next != nullptr) {
            dummy.next->prev = nullptr;
        }
        return dummy.next;
    }

    static impl::ListNode<T>* tail_(impl::ListNode<T>* node) {
        while (node->next != nullptr) {
            node = node->next;
        }
        return node;
    }
private:
    template <typename U>
    void insert_before_(impl::ListNode<T>* pos, U&& value) {
        auto* node = new impl::ListNode<T>{std::forward<U>(value), pos->prev, pos};
        pos->prev->next = node;
        pos->prev = node;
        ++size_;
    }

    template <typename U>
    void insert_after_(impl::ListNode<T>* pos, U&& value) {
        auto* node = new impl::ListNode<T>{std::forward<U>(value), pos, pos->next};
        pos->next->prev = node;
        pos->next = node;
        ++size_;
    }

    void delete_node_(impl::ListNode<T>* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        delete node;
        --size_;
    }

    mutable impl::ListNode<T> sentinel_{};
    SizeType size_{0};
};

}  // namespace mySTL
